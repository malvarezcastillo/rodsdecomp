#include "nitro/spi/ARM7/pm.h"

#include <nitro/hw/ARM7/ioreg_SPI.h>
#include <nitro/os/common/interrupt.h>
#include <nitro/spi/common/pm_common.h>

BOOL PMi_Initialized = FALSE;
PMWork PMi_Work;

#define PMi_GetPxiCommand(x) (((x) & 0xFF00) >> 8)
#define PMi_GetPxiIndex(x)   (((x) & SPI_PXI_INDEX_MASK) >> SPI_PXI_INDEX_SHIFT)
#define PMi_GetPxiData(x)    (((x) & SPI_PXI_DATA_MASK) >> SPI_PXI_DATA_SHIFT)
#define PMi_GetPxiDataLo(x)  (((x) & 0xFF) >> SPI_PXI_DATA_SHIFT)

void PM_Init(void)
{
    PMi_Initialized = TRUE;
    PMi_Work.status = PM_STATUS_READY;

    for (int i = 0; i < SPI_PXI_CONTINUOUS_PACKET_MAX; i++) {
        PMi_Work.command[i] = 0;
    }
}

void PM_AnalyzeCommand(u32 data)
{
    if (data & SPI_PXI_START_BIT) {
        for (int i = 0; i < SPI_PXI_CONTINUOUS_PACKET_MAX; i++) {
            PMi_Work.command[i] = 0;
        }
    }

    PMi_Work.command[PMi_GetPxiIndex(data)] = PMi_GetPxiData(data);

    if (data & SPI_PXI_END_BIT) {
        u16 command = PMi_GetPxiCommand(PMi_Work.command[0]);

        switch (command) {
        case SPI_PXI_COMMAND_PM_SYNC:
            while (PXI_SendWordByFifo(PXI_FIFO_TAG_PM, PMi_MakeResult(SPI_PXI_COMMAND_PM_SYNC, PM_RESULT_SUCCESS), FALSE) < 0) {
            }
            break;

        case SPI_PXI_COMMAND_PM_SLEEP_START:
            if (!SPIi_SetEntry(SPI_DEVICE_TYPE_PM, command, 2, PMi_GetPxiDataLo(PMi_Work.command[0]), PMi_GetPxiData(PMi_Work.command[1]))) {
                PMi_ReturnResult(command, 0xFFFF, TRUE);
            }
            break;

        case SPI_PXI_COMMAND_PM_UTILITY:
            if (!SPIi_SetEntry(SPI_DEVICE_TYPE_PM, command, 2, PMi_GetPxiDataLo(PMi_Work.command[0]), PMi_GetPxiData(PMi_Work.command[1]))) {
                PMi_ReturnResult(command, 0xFFFF, TRUE);
            }
            break;

        default:
            PMi_ReturnResult(command, SPI_PXI_RESULT_INVALID_COMMAND, FALSE);
            break;
        }
    }
}

void PM_ExecuteProcess(SPIEntry *entry)
{
    OSIntrMode e = OS_DisableInterrupts();
    if (!SPIi_CheckException(SPI_DEVICE_TYPE_PM)) {
        OS_RestoreInterrupts(e);
        PMi_ReturnResult(entry->process, 0xFFFF, TRUE);
        return;
    }
    SPIi_GetException(SPI_DEVICE_TYPE_PM);
    OS_RestoreInterrupts(e);

    switch (entry->process) {
    case SPI_PXI_COMMAND_PM_SLEEP_START:
        while (PXI_SendWordByFifo(PXI_FIFO_TAG_PM, PMi_MakeResult(SPI_PXI_COMMAND_PM_SLEEP_START, PM_RESULT_SUCCESS), FALSE) < 0) {
        }
        PMi_Work.status = PM_STATUS_START_SLEEP;
        PMi_DoSleep(entry->arg[0] & (PM_TRIGGER_KEY | PM_TRIGGER_RTC_ALARM | PM_TRIGGER_COVER_OPEN | PM_TRIGGER_CARD | PM_TRIGGER_CARTRIDGE),
            entry->arg[1],
            entry->arg[0] & (PM_BACKLIGHT_RECOVER_TOP_ON | PM_BACKLIGHT_RECOVER_BOTTOM_ON));
        break;

    case SPI_PXI_COMMAND_PM_UTILITY: {
        PMi_Work.status = PM_STATUS_UTILITY;
        u32 number = entry->arg[0];
        u32 parameter = entry->arg[1];

        if (number == PM_UTIL_FORCE_POWER_OFF) {
            while (PXI_SendWordByFifo(PXI_FIFO_TAG_PM, PMi_MakeResult(SPI_PXI_COMMAND_PM_UTILITY, PM_RESULT_SUCCESS), FALSE) < 0) {
            }
        }
        PMi_ReturnResult(SPI_PXI_COMMAND_PM_UTILITY, PMi_SwitchUtilityProc(number, parameter), FALSE);
    } break;

    case SPI_PXI_COMMAND_PM_SELF_BLINK:
        PMi_SetLED(entry->arg[0]);
        break;

    default:
        PMi_ReturnResult(entry->process, SPI_PXI_RESULT_INVALID_COMMAND, FALSE);
    }

    SPIi_ReleaseException(SPI_DEVICE_TYPE_PM);
}
