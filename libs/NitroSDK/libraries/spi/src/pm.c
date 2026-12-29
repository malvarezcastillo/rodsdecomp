#include <nitro/spi/ARM9/pm.h>
#include <nitro/pxi.h>
#include <nitro/gx.h>
#include <nitro/mi.h>
#include <nitro/spi/common/config.h>
#include <nitro/ctrdg.h>
#include <nitro/mb.h>

typedef struct {
    BOOL lock;
    PMCallback callback;
    void * callbackArg;
    u16 * work;
} PMiWork;

#define PMi_LCD_WAIT_CYCLES 0x360000
#define PMi_RETRY_WAIT_CYCLES (HW_CPU_CLOCK_ARM9 / 100)
#define PMi_POWER_ON_WAIT_CYCLES 10

#define PMi_UNUSED_RESULT 0xffff0000

#define PMi_SetCallback(cb, arg)           \
    do {                                   \
        PMi_Work.callback = (cb);          \
        PMi_Work.callbackArg = (void *)(arg); \
    } while (0)

inline u32 PMi_MakeData1 (u32 bit, u32 seq, u32 command, u32 data) {
    return (bit) | ((seq) << SPI_PXI_INDEX_SHIFT) | ((command) << 8) | ((data) & 0xff);
}

inline u32 PMi_MakeData2 (u32 bit, u32 seq, u32 data) {
    return (bit) | ((seq) << SPI_PXI_INDEX_SHIFT) | ((data) & 0xffff);
}

extern void PXIi_HandlerRecvFifoNotEmpty(void);

static void PMi_WaitBusyInIrq(void);
static void PMi_LCDOnAvoidReset(void);
static u32 PMi_SetAmp(PMAmpSwitch status);

void PMi_PrependList(PMSleepCallbackInfo * * listp, PMSleepCallbackInfo * info);
void PMi_AppendList(PMSleepCallbackInfo * * listp, PMSleepCallbackInfo * info);
void PMi_DeleteList(PMSleepCallbackInfo * * listp, PMSleepCallbackInfo * info);
void PMi_ExecuteList(PMSleepCallbackInfo * listp);

static volatile BOOL PMi_SleepEndFlag;
static u32 PMi_DispOffCount;
static u32 PMi_LCDCount;
static PMSleepCallbackInfo * PMi_PreSleepCallbackList = NULL;
static PMSleepCallbackInfo * PMi_PostSleepCallbackList = NULL;
static PMAmpSwitch sAmpSwitch = PM_AMP_OFF;
static u16 PMi_IsInit = FALSE;
static PMiWork PMi_Work;

static void (* PMi_WaitBusyFunc)(void) = PMi_WaitBusyInIrq;

static BOOL PMi_Lock (void) {
    if (PMi_Work.lock) {
        return FALSE;
    }
    PMi_Work.lock = TRUE;
    return TRUE;
}

static void PMi_WaitBusyInIrq (void) {
    volatile BOOL * p = &PMi_Work.lock;

    while (*p) {
        if (OS_GetProcMode() == OS_PROCMODE_IRQ) {
            PXIi_HandlerRecvFifoNotEmpty();
        }
    }
}

static void PMi_WaitBusy (void) {
    volatile BOOL * p = &PMi_Work.lock;

    while (*p) {
        if (OS_GetCpsrIrq() == OS_INTRMODE_IRQ_DISABLE || reg_OS_IME == 0) {
            PXIi_HandlerRecvFifoNotEmpty();
        }
    }
}

static void PMi_WaitBusyInIrqOrDisabled (void) {
    volatile BOOL * p = &PMi_Work.lock;

    while (*p) {
        if (OS_GetCpsrIrq() == OS_INTRMODE_IRQ_DISABLE || reg_OS_IME == 0 || OS_GetProcMode() == OS_PROCMODE_IRQ) {
            PXIi_HandlerRecvFifoNotEmpty();
        }
    }
}

static void PMi_DummyCallback (u32 result, void * arg) {
    if (arg) {
        *(u32 *)arg = result;
    }
}

static void PMi_CallCallbackAndUnlock (u32 result) {
    PMCallback callback = PMi_Work.callback;
    void * arg = PMi_Work.callbackArg;

    PMi_Work.lock = FALSE;

    if (callback) {
        PMi_Work.callback = NULL;
        (callback)(result, arg);
    }
}

void PM_Init (void) {
    if (PMi_IsInit) {
        return;
    }
    PMi_IsInit = TRUE;

    PMi_Work.lock = FALSE;
    PMi_Work.callback = NULL;

    PXI_Init();
    while (!PXI_IsCallbackReady(PXI_FIFO_TAG_PM, PXI_PROC_ARM7)) {
        SVC_WaitByLoop(100);
    }

    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_PM, PMi_CommonCallback);

    PMi_LCDCount = PMi_DispOffCount = OS_GetVBlankCount();
}

void PMi_CommonCallback (PXIFifoTag tag, u32 data, BOOL err) {
#pragma unused( tag )

    u16 command = (u16)((data & SPI_PXI_RESULT_COMMAND_MASK) >> SPI_PXI_RESULT_COMMAND_SHIFT);
    u16 pxiResult = (u16)((data & SPI_PXI_RESULT_DATA_MASK) >> SPI_PXI_RESULT_DATA_SHIFT);

    if (err) {
        u32 errorResult;

        switch (command) {
        case SPI_PXI_COMMAND_PM_UTILITY:
        case SPI_PXI_COMMAND_PM_SLEEP_START:
            errorResult = PM_RESULT_BUSY;
            break;
        default:
            errorResult = PM_RESULT_ERROR;
            break;
        }
        PMi_CallCallbackAndUnlock(errorResult);
        return;
    }

    switch (command) {
    case SPI_PXI_COMMAND_PM_UTILITY:
        if (PMi_Work.work) {
            *PMi_Work.work = pxiResult;
        }
        pxiResult = PM_RESULT_SUCCESS;
        break;
    case SPI_PXI_COMMAND_PM_SYNC:
        pxiResult = PM_RESULT_SUCCESS;
        break;
    case SPI_PXI_COMMAND_PM_SLEEP_START:
        break;
    case SPI_PXI_COMMAND_PM_SLEEP_END:
        PMi_SleepEndFlag = TRUE;
        break;
    }

    PMi_CallCallbackAndUnlock(pxiResult);
}

static void PMi_TryToSendPxiDataTillSuccess (u32 * data, int num) {
    volatile u32 commandResult;
    int n;

    while (TRUE) {
        OSIntrMode enabled = OS_DisableInterrupts();

        if (!PMi_Lock()) {
            (void)OS_RestoreInterrupts(enabled);
            continue;
        }

        commandResult = PMi_UNUSED_RESULT;
        PMi_SetCallback(PMi_DummyCallback, &commandResult);

        for (n = 0; n < num; n++) {
            PMi_SendPxiData(data[n]);
        }
        (void)OS_RestoreInterrupts(enabled);

        while (commandResult == PMi_UNUSED_RESULT) {
            OS_SpinWait(PMi_RETRY_WAIT_CYCLES);
        }
        if (commandResult == PM_RESULT_SUCCESS) {
            return;
        }
        OS_SpinWait(PMi_RETRY_WAIT_CYCLES);
    }
}

u32 PMi_SendSleepStart (u16 trigger, u16 keyIntrData) {
    u32 data[2];

    data[0] = PMi_MakeData1(SPI_PXI_START_BIT | SPI_PXI_END_BIT, 0, SPI_PXI_COMMAND_PM_SYNC, 0);
    PMi_TryToSendPxiDataTillSuccess(data, 1);

    while (PMi_SetLCDPower(PM_LCD_POWER_OFF, PM_LED_BLINK_LOW, FALSE, TRUE) != TRUE) {
    }

    data[0] = PMi_MakeData1(SPI_PXI_START_BIT, 0, SPI_PXI_COMMAND_PM_SLEEP_START, trigger);
    data[1] = PMi_MakeData2(SPI_PXI_END_BIT, 1, keyIntrData);
    PMi_TryToSendPxiDataTillSuccess(data, 2);

    return PM_SUCCESS;
}

u32 PM_SendUtilityCommandAsync (u32 number, u16 parameter, u16 * retValue, PMCallback callback, void * arg) {
    OSIntrMode enabled = OS_DisableInterrupts();

    if (!PMi_Lock()) {
        (void)OS_RestoreInterrupts(enabled);
        return PM_BUSY;
    }
    PMi_SetCallback(callback, arg);
    PMi_Work.work = retValue;

    PMi_SendPxiData(PMi_MakeData1(SPI_PXI_START_BIT, 0, SPI_PXI_COMMAND_PM_UTILITY, number));
    PMi_SendPxiData(PMi_MakeData2(SPI_PXI_END_BIT, 1, parameter));

    (void)OS_RestoreInterrupts(enabled);
    return PM_SUCCESS;
}

u32 PM_SendUtilityCommand (u32 number, u16 parameter, u16 * retValue) {
    u32 commandResult;
    u32 sendResult =
        PM_SendUtilityCommandAsync(number, parameter, retValue, PMi_DummyCallback, &commandResult);
    if (sendResult == PM_SUCCESS) {
        PMi_WaitBusyFunc();
        return commandResult;
    }
    return sendResult;
}

u32 PMi_SetLEDAsync (PMLEDStatus status, PMCallback callback, void * arg) {
    u32 command;

    switch (status) {
    case PM_LED_ON:
        command = PM_UTIL_LED_ON;
        break;
    case PM_LED_BLINK_HIGH:
        command = PM_UTIL_LED_BLINK_HIGH_SPEED;
        break;
    case PM_LED_BLINK_LOW:
        command = PM_UTIL_LED_BLINK_LOW_SPEED;
        break;
    default:
        command = 0;
    }

    return (command) ? PM_SendUtilityCommandAsync(command, 0, NULL, callback, arg) : PM_INVALID_COMMAND;
}

u32 PMi_SetLED (PMLEDStatus status) {
    u32 commandResult;
    u32 sendResult = PMi_SetLEDAsync(status, PMi_DummyCallback, &commandResult);
    if (sendResult == PM_SUCCESS) {
        PMi_WaitBusyFunc();
        return commandResult;
    }
    return sendResult;
}

u32 PM_SetBackLightAsync (PMLCDTarget target, PMBackLightSwitch sw, PMCallback callback, void * arg) {
    u32 command = 0;

    if (target == PM_LCD_TOP) {
        if (sw == PM_BACKLIGHT_ON) {
            command = PM_UTIL_LCD2_BACKLIGHT_ON;
        }
        if (sw == PM_BACKLIGHT_OFF) {
            command = PM_UTIL_LCD2_BACKLIGHT_OFF;
        }
    } else if (target == PM_LCD_BOTTOM) {
        if (sw == PM_BACKLIGHT_ON) {
            command = PM_UTIL_LCD1_BACKLIGHT_ON;
        }
        if (sw == PM_BACKLIGHT_OFF) {
            command = PM_UTIL_LCD1_BACKLIGHT_OFF;
        }
    } else if (target == PM_LCD_ALL) {
        if (sw == PM_BACKLIGHT_ON) {
            command = PM_UTIL_LCD12_BACKLIGHT_ON;
        }
        if (sw == PM_BACKLIGHT_OFF) {
            command = PM_UTIL_LCD12_BACKLIGHT_OFF;
        }
    }

    return (command) ? PM_SendUtilityCommandAsync(command, 0, NULL, callback, arg) : PM_INVALID_COMMAND;
}

u32 PM_SetBackLight (PMLCDTarget target, PMBackLightSwitch sw) {
    u32 commandResult;
    u32 sendResult = PM_SetBackLightAsync(target, sw, PMi_DummyCallback, &commandResult);
    if (sendResult == PM_SUCCESS) {
        PMi_WaitBusyFunc();
        return commandResult;
    }
    return sendResult;
}

u32 PM_ForceToPowerOffAsync (PMCallback callback, void * arg) {
    void (* waitBusy)(void) = PMi_WaitBusyFunc;

    PMi_WaitBusyFunc = PMi_WaitBusyInIrqOrDisabled;
    PMi_LCDOnAvoidReset();
    PMi_WaitBusyFunc = waitBusy;

    return PM_SendUtilityCommandAsync(PM_UTIL_FORCE_POWER_OFF, 0, NULL, callback, arg);
}

u32 PM_ForceToPowerOff (void) {
    u32 commandResult;
    u32 sendResult = PM_ForceToPowerOffAsync(PMi_DummyCallback, &commandResult);
    if (sendResult == PM_SUCCESS) {
        PMi_WaitBusyFunc = PMi_WaitBusy;
        PMi_WaitBusyFunc();
        PMi_WaitBusyFunc = PMi_WaitBusyInIrq;
        return commandResult;
    }
    return sendResult;
}

u32 PMi_ForceToPowerOff (void) {
    while (PM_ForceToPowerOff() != PM_SUCCESS) {
        OS_SpinWait(PMi_RETRY_WAIT_CYCLES);
    }

    (void)OS_DisableInterrupts();
    MI_StopAllDma();

    while (TRUE) {
        OS_Halt();
    }
}

u32 PM_SetAmp (PMAmpSwitch status) {
    sAmpSwitch = status;
    return PMi_SetAmp(status);
}

static u32 PMi_SetAmp (PMAmpSwitch status) {
    if (PM_GetLCDPower()) {
        return PM_SendUtilityCommand(PM_UTIL_SET_AMP, (u16)status, NULL);
    } else {
        return PM_RESULT_SUCCESS;
    }
}

u32 PM_GetBackLight (PMBackLightSwitch * top, PMBackLightSwitch * bottom) {
    u16 status;
    u32 result;

    if ((result = PM_SendUtilityCommand(PM_UTIL_GET_STATUS, PM_UTIL_PARAM_BACKLIGHT, &status)) == PM_SUCCESS) {
        if (top) {
            *top = (status & PMIC_CTL_BKLT2) ? PM_BACKLIGHT_ON : PM_BACKLIGHT_OFF;
        }
        if (bottom) {
            *bottom = (status & PMIC_CTL_BKLT1) ? PM_BACKLIGHT_ON : PM_BACKLIGHT_OFF;
        }
    }

    return result;
}

void PMi_SendPxiData (u32 data) {
    while (PXI_SendWordByFifo(PXI_FIFO_TAG_PM, data, FALSE) != PXI_FIFO_SUCCESS) {
    }
}

void PM_GoSleepMode (PMWakeUpTrigger trigger, PMLogic logic, u16 keyPattern) {
    BOOL prepIrq;
    OSIntrMode prepIntrMode;
    OSIrqMask prepIntrMask;
    BOOL powerOffFlag = FALSE;

    PMBackLightSwitch preTop;
    PMBackLightSwitch preBottom;

    u32 preGX;
    u32 preGXS;
    PMLCDPower preLCDPower;

    PMi_ExecuteList(PMi_PreSleepCallbackList);

    prepIrq = OS_DisableIrq();
    prepIntrMode = OS_DisableInterrupts();
    prepIntrMask = OS_DisableIrqMask((1 << OS_IRQ_TABLE_MAX) - 1);

    {
        OSIntrMode intr = OS_IE_FIFO_RECV | (OS_IsTickAvailable()? OS_IE_TIMER0: 0);
        (void)OS_SetIrqMask(intr);
    }
    (void)OS_RestoreInterrupts(prepIntrMode);
    (void)OS_EnableIrq();

    if (trigger & PM_TRIGGER_CARD) {
        if (MB_IsMultiBootChild()) {
            trigger &= ~PM_TRIGGER_CARD;
        }
    }

    if (trigger & PM_TRIGGER_CARTRIDGE) {
        if (!CTRDG_IsExisting()) {
            trigger &= ~PM_TRIGGER_CARTRIDGE;
        }
    }

    preGX = reg_GX_DISPCNT;
    preGXS = reg_GXS_DB_DISPCNT;
    preLCDPower = PM_GetLCDPower();

    while (PM_GetBackLight(&preTop, &preBottom) != PM_SUCCESS) {
        OS_SpinWait(PMi_RETRY_WAIT_CYCLES);
    }
    while (PM_SetBackLight(PM_LCD_ALL, PM_BACKLIGHT_OFF) != PM_SUCCESS) {
        OS_SpinWait(PMi_RETRY_WAIT_CYCLES);
    }

    {
        vu32 vcount = OS_GetVBlankCount();
        while (vcount == OS_GetVBlankCount()) {
        }
        vcount = OS_GetVBlankCount();

        reg_GX_DISPCNT = reg_GX_DISPCNT & ~REG_GX_DISPCNT_MODE_MASK;
        GXS_DispOff();

        while (vcount == OS_GetVBlankCount()) {
        }
        vcount = OS_GetVBlankCount();
        while (vcount == OS_GetVBlankCount()) {
        }
    }

    {
        u16 param;

        PMi_SleepEndFlag = FALSE;

        param = (u16)(trigger
                      | (preTop ? PM_BACKLIGHT_RECOVER_TOP_ON : PM_BACKLIGHT_RECOVER_TOP_OFF)
                      | (preBottom ? PM_BACKLIGHT_RECOVER_BOTTOM_ON : PM_BACKLIGHT_RECOVER_BOTTOM_OFF));
        (void)PMi_SendSleepStart(param, (u16)(logic | keyPattern));
    }

    while (!PMi_SleepEndFlag) {
        OS_Halt();
    }

    if ((trigger & PM_TRIGGER_CARD) && (OS_GetRequestIrqMask() & OS_IE_CARD_IREQ)) {
        powerOffFlag = TRUE;
    }

    if (!powerOffFlag) {
        if (preLCDPower == PM_LCD_POWER_ON) {
            while (PMi_SetLCDPower(PM_LCD_POWER_ON, PM_LED_ON, TRUE, TRUE) != TRUE) {
            }
        } else {
            while (PMi_SetLED(PM_LED_ON) != PM_SUCCESS) {
                OS_SpinWait(PMi_RETRY_WAIT_CYCLES);
            }
        }

        reg_GX_DISPCNT = preGX;
        reg_GXS_DB_DISPCNT = preGXS;
    }

    OS_SpinWait(PMi_LCD_WAIT_CYCLES);

    (void)OS_DisableInterrupts();
    (void)OS_SetIrqMask(prepIntrMask);
    (void)OS_RestoreInterrupts(prepIntrMode);
    (void)OS_RestoreIrq(prepIrq);

    if (powerOffFlag) {
        PMi_ForceToPowerOff();
    }

    PMi_ExecuteList(PMi_PostSleepCallbackList);
}

#define PMi_WAIT_FRAME 7
#define PMi_DISP_OFF_WAIT_FRAME 2

BOOL PMi_SetLCDPower (PMLCDPower sw, PMLEDStatus led, BOOL skip, BOOL isSync) {
    switch (sw) {
    case PM_LCD_POWER_ON:

        if (!skip && OS_GetVBlankCount() - PMi_LCDCount <= PMi_WAIT_FRAME) {
            return FALSE;
        }

        if (led != PM_LED_NONE) {
            if (isSync) {
                while (PMi_SetLED(led) != PM_SUCCESS) {
                    OS_SpinWait(PMi_RETRY_WAIT_CYCLES);
                }
            } else {
                while (PMi_SetLEDAsync(led, NULL, NULL) != PM_SUCCESS) {
                    OS_SpinWait(PMi_RETRY_WAIT_CYCLES);
                }
            }
        }

        (void)GXi_PowerLCD(TRUE);

        while (PMi_SetAmp(sAmpSwitch) != PM_SUCCESS) {
            OS_SpinWait(PMi_RETRY_WAIT_CYCLES);
        }
        break;

    case PM_LCD_POWER_OFF:

        while (PMi_SetAmp(PM_AMP_OFF) != PM_SUCCESS) {
            OS_SpinWait(PMi_RETRY_WAIT_CYCLES);
        }

        if (OS_GetVBlankCount() - PMi_DispOffCount <= PMi_DISP_OFF_WAIT_FRAME) {
            OS_WaitVBlankIntr();
            OS_WaitVBlankIntr();
        }
        (void)GXi_PowerLCD(FALSE);

        PMi_LCDCount = OS_GetVBlankCount();

        if (led != PM_LED_NONE) {
            if (isSync) {
                while (PMi_SetLED(led) != PM_SUCCESS) {
                    OS_SpinWait(PMi_RETRY_WAIT_CYCLES);
                }
            } else {
                while (PMi_SetLEDAsync(led, NULL, NULL) != PM_SUCCESS) {
                    OS_SpinWait(PMi_RETRY_WAIT_CYCLES);
                }
            }
        }
        break;

    default:

        break;
    }

    return TRUE;
}

BOOL PM_SetLCDPower (PMLCDPower sw) {
    if (sw != PM_LCD_POWER_ON) {
        sw = PM_LCD_POWER_OFF;
    }
    return PMi_SetLCDPower(sw, PM_LED_NONE, FALSE, TRUE);
}

PMLCDPower PM_GetLCDPower (void) {
    return (reg_GX_POWCNT & REG_GX_POWCNT_LCD_MASK) ? PM_LCD_POWER_ON : PM_LCD_POWER_OFF;
}

u32 PMi_GetLCDOffCount (void) {
    return PMi_LCDCount;
}

u32 PMi_SendLEDPatternCommand (PMLEDPattern pattern) {
    return PM_SendUtilityCommand(PM_UTIL_SET_BLINK, (u16)pattern, NULL);
}

u32 PM_GetLEDPattern (PMLEDPattern * patternBuf) {
    u16 status;
    u32 result;

    if ((result = PM_SendUtilityCommand(PM_UTIL_GET_STATUS, PM_UTIL_PARAM_BLINK, &status)) == PM_SUCCESS) {
        if (patternBuf) {
            *patternBuf = (PMLEDPattern)status;
        }
    }

    return result;
}

void PMi_PrependList (PMSleepCallbackInfo * * listp, PMSleepCallbackInfo * info) {
    if (!listp) {
        return;
    }

    info->next = *listp;
    *listp = info;
}

void PMi_AppendList (PMSleepCallbackInfo * * listp, PMSleepCallbackInfo * info) {
    if (!listp) {
        return;
    }

    if (!*listp) {
        info->next = NULL;
        *listp = info;
    } else {
        PMSleepCallbackInfo * p = *listp;
        while (p->next) {
            p = p->next;
        }

        info->next = p->next;
        p->next = info;
    }
}

void PMi_DeleteList (PMSleepCallbackInfo * * listp, PMSleepCallbackInfo * info) {
    PMSleepCallbackInfo * p;
    PMSleepCallbackInfo * pre;
    OSIntrMode enabled;

    if (!listp) {
        return;
    }

    enabled = OS_DisableInterrupts();

    pre = p = *listp;
    while (p) {
        if (p == info) {
            if (p == pre) {
                *listp = p->next;
            } else {
                pre->next = p->next;
            }
            break;
        }

        pre = p;
        p = p->next;
    }

    (void)OS_RestoreInterrupts(enabled);
}

void PMi_ExecuteList (PMSleepCallbackInfo * listp) {
    while (listp) {
        (listp->callback) (listp->arg);

        listp = listp->next;
    }
}

void PM_AppendPreSleepCallback (PMSleepCallbackInfo * info) {
    PMi_AppendList(&PMi_PreSleepCallbackList, info);
}

void PM_PrependPreSleepCallback (PMSleepCallbackInfo * info) {
    PMi_PrependList(&PMi_PreSleepCallbackList, info);
}

void PM_AppendPostSleepCallback (PMSleepCallbackInfo * info) {
    PMi_AppendList(&PMi_PostSleepCallbackList, info);
}

void PM_PrependPostSleepCallback (PMSleepCallbackInfo * info) {
    PMi_PrependList(&PMi_PostSleepCallbackList, info);
}

void PM_DeletePreSleepCallback (PMSleepCallbackInfo * info) {
    PMi_DeleteList(&PMi_PreSleepCallbackList, info);
}

void PM_DeletePostSleepCallback (PMSleepCallbackInfo * info) {
    PMi_DeleteList(&PMi_PostSleepCallbackList, info);
}

static void PMi_LCDOnAvoidReset (void) {
    OS_SpinWait(PMi_LCD_WAIT_CYCLES);

    if (PM_GetLCDPower() != PM_LCD_POWER_ON) {
        while (PM_SetBackLight(PM_LCD_ALL, PM_BACKLIGHT_OFF) != PM_SUCCESS) {
            OS_SpinWait(PMi_RETRY_WAIT_CYCLES);
        }
        while (!PM_SetLCDPower(PM_LCD_POWER_ON)) {
            OS_SpinWait(PMi_POWER_ON_WAIT_CYCLES);
        }
    }
}
