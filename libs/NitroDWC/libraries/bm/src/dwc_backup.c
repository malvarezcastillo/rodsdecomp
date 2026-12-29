#include <nitro.h>
#include <string.h>
#include <bm/dwc_backup.h>
#include <bm/dwc_bm_init.h>

#define NVRAM_COMMAND_READ 1
#define NVRAM_COMMAND_WRITE_ENABLE 2
#define NVRAM_COMMAND_WRITE 3
#define NVRAM_COMMAND_CHECK_ENABLED 4
#define NVRAM_COMMAND_CHECK_WRITTEN 5
#define NVRAM_COMMAND_RESET 6
#define NVRAM_COMMAND_WRITE_DISABLE 7

#define NVRAM_STATUS_WRITING 0x01
#define NVRAM_STATUS_WRITE_ENABLED 0x02
#define NVRAM_STATUS_ERROR 0x20

#define NVRAM_WRITE_TIMEOUT 4000

#define NVRAM_WAIT_LOOPS 0x40000

#define NVRAM_WORD_FIRST(command, data) (SPI_PXI_START_BIT | ((command) << SPI_PXI_RESULT_COMMAND_SHIFT) | (data))
#define NVRAM_WORD(index, data) (((index) << SPI_PXI_INDEX_SHIFT) | (data))
#define NVRAM_WORD_LAST(index, data) (SPI_PXI_END_BIT | ((index) << SPI_PXI_INDEX_SHIFT) | (data))

const u8 data_ov062_021c67b0[4] = {0, 0, 0, 0};

static volatile u16 data_ov062_021cffd4;
static u32 data_ov062_021cffdc;
static volatile BOOL data_ov062_021cffd8;
static u8 Wifi[DWC_BACKUP_WIFI_ID_SIZE];
static u8 data_ov062_021d0000[32] ATTRIBUTE_ALIGN(32);

static BOOL NVRAMm_ExecuteCommand(int command, u32 address, u16 size, const u8 *buffer);
static BOOL readNvram(u32 address, u32 size, void *dest);
static void writeNvram(u32 address, u16 size, const void *src);
static BOOL verify(const void *data, u32 address, u32 size, void *buffer);
static BOOL writeDisable(void);
static void Callback_NVRAM(PXIFifoTag tag, u32 data, BOOL error);

BOOL DWCi_BM_GetApInfo(void *config) {
    return readNvram(data_ov062_021cffdc, DWC_BACKUP_PAGE_SIZE * DWC_BACKUP_CONFIG_MAX, config) ? TRUE : FALSE;
}

void DWCi_BM_GetWiFiInfo(DWCWiFiInfo *info) {
    MI_CpuCopy8(&Wifi[0], &info->attestedUserId, 6);
    info->attestedUserId &= 0x7ffffffffff;

    MI_CpuCopy8(&Wifi[5], &info->notAttestedUserId, 6);
    info->notAttestedUserId >>= 3;
    info->notAttestedUserId &= 0x7ffffffffff;

    MI_CpuCopy8(&Wifi[10], &info->pass, 2);
    info->pass >>= 6;
    info->pass &= 0x3ff;

    MI_CpuCopy8(&Wifi[12], &info->randomHistory, 2);
}

BOOL DWCi_BM_SetWiFiInfo(const DWCWiFiInfo *info, void *work) {
    int i;
    u32 address = data_ov062_021cffdc;
    u8 *page = work;

    DWCi_BACKUPlConvWifiInfo(info);
    MATHi_CRC16InitTableRev((MATHCRC16Table *)&page[0x200], 0xa001);

    for (i = 0; i < 2; i++) {
        if (!readNvram(address, DWC_BACKUP_PAGE_SIZE, page)) {
            OS_Terminate();
            return FALSE;
        }
        MI_CpuCopy8(Wifi, &page[0xf0], DWC_BACKUP_WIFI_ID_SIZE);
        *(u16 *)&page[0xfe] = MATH_CalcCRC16((MATHCRC16Table *)&page[0x200], page, 0xfe);
        do {
            writeNvram(address, DWC_BACKUP_PAGE_SIZE, page);
        } while (!verify(page, address, DWC_BACKUP_PAGE_SIZE, &page[0x100]));
        address += DWC_BACKUP_PAGE_SIZE;
    }

    return writeDisable() ? TRUE : FALSE;
}

BOOL DWCi_BACKUPlInit(void *work) {
    u16 *offset = work;

    if (!readNvram(NVRAM_CONFIG_DATA_OFFSET_ADDRESS, 0x20, offset)) {
        return FALSE;
    }
    // The settings are before the user information
    data_ov062_021cffdc = (*offset << NVRAM_CONFIG_DATA_OFFSET_SHIFT) - DWC_BACKUP_PAGE_SIZE * DWC_BACKUP_PAGE_MAX;
    return TRUE;
}

BOOL DWCi_BACKUPlRead(void *dest) {
    return readNvram(data_ov062_021cffdc, DWC_BACKUP_PAGE_SIZE * DWC_BACKUP_PAGE_MAX, dest) ? TRUE : FALSE;
}

BOOL DWCi_BACKUPlWritePage(const void *data, const BOOL *pages, void *work) {
    int i;
    u32 address = data_ov062_021cffdc;
    const u8 *page = data;

    for (i = 0; i < DWC_BACKUP_PAGE_MAX; i++) {
        if (pages[i]) {
            do {
                writeNvram(address, DWC_BACKUP_PAGE_SIZE, page);
            } while (!verify(page, address, DWC_BACKUP_PAGE_SIZE, work));
        }
        page += DWC_BACKUP_PAGE_SIZE;
        address += DWC_BACKUP_PAGE_SIZE;
    }
    return writeDisable() ? TRUE : FALSE;
}

BOOL DWCi_BACKUPlWriteAll(void *work) {
    int i;
    u32 address = data_ov062_021cffdc;
    DWCBackupWork *backup = work;
    DWCBackupPage *page = backup->pages;

    for (i = 0; i < DWC_BACKUP_PAGE_MAX; i++) {
        backup->pages[i].crc = MATH_CalcCRC16(&backup->crcTable, page, sizeof(DWCBackupPage) - sizeof(u16));
        do {
            writeNvram(address, sizeof(DWCBackupPage), page);
        } while (!verify(page, address, sizeof(DWCBackupPage), backup->verify));
        page++;
        address += DWC_BACKUP_PAGE_SIZE;
    }
    return writeDisable() ? TRUE : FALSE;
}

void DWCi_BACKUPlSetWiFi(const void *wifiId) {
    MI_CpuCopy8(wifiId, Wifi, DWC_BACKUP_WIFI_ID_SIZE);
}

u8 DWCi_BACKUPlConvMaskCidr(const u8 *mask) {
    int count;
    int i;
    int j;

    for (i = 0, count = 0; i < 4; i++) {
        for (j = 0; j < 8; j++) {
            if ((mask[i] >> j) & 1) {
                count++;
            }
        }
    }
    return count;
}

void DWCi_BACKUPlConvMaskAddr(int cidr, u8 *mask) {
    int i;
    u32 bits = 0xffffffff;

    bits ^= bits >> cidr;
    for (i = 0; i < 4; i++) {
        mask[i] = bits >> (24 - i * 8);
    }
}

BOOL DWC_BACKUPlCheckSsid(const u8 *ssid) {
    int i;

    for (i = 0; i < 32; i++) {
        if (ssid[i] != 0) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL DWC_BACKUPlCheckIp(const u8 *address, const u8 *mask) {
    u32 addressBits;
    u32 maskBits;

    if (!DWC_BACKUPlCheckAddress(address)) {
        return FALSE;
    }
    MI_CpuCopy8(address, &addressBits, sizeof(addressBits));
    MI_CpuCopy8(mask, &maskBits, sizeof(maskBits));
    return (addressBits & ~maskBits) ? TRUE : FALSE;
}

BOOL DWC_BACKUPlCheckAddress(const u8 *address) {
    if (address[0] == 127) {
        return FALSE;
    }
    if (address[0] < 1) {
        return FALSE;
    }
    if (address[0] > 223) {
        return FALSE;
    }
    return TRUE;
}

static inline BOOL NVRAMm_WriteEnable(void) {
    if (PXI_SendWordByFifo(PXI_FIFO_TAG_NVRAM, NVRAM_WORD_FIRST(SPI_PXI_COMMAND_NVRAM_WREN, SPI_PXI_END_BIT), FALSE) < 0) {
        return FALSE;
    }
    return TRUE;
}

static inline BOOL NVRAMm_WriteDisable(void) {
    if (PXI_SendWordByFifo(PXI_FIFO_TAG_NVRAM, NVRAM_WORD_FIRST(SPI_PXI_COMMAND_NVRAM_WRDI, SPI_PXI_END_BIT), FALSE) < 0) {
        return FALSE;
    }
    return TRUE;
}

static inline BOOL NVRAMm_ReadStatus(u8 *status) {
    if (PXI_SendWordByFifo(PXI_FIFO_TAG_NVRAM, NVRAM_WORD_FIRST(SPI_PXI_COMMAND_NVRAM_RDSR, (u32)status >> 24), FALSE) < 0) {
        return FALSE;
    }
    if (PXI_SendWordByFifo(PXI_FIFO_TAG_NVRAM, NVRAM_WORD(1, ((u32)status >> 8) & 0xffff), FALSE) < 0) {
        return FALSE;
    }
    if (PXI_SendWordByFifo(PXI_FIFO_TAG_NVRAM, NVRAM_WORD_LAST(2, ((u32)status << 8) & 0xff00), FALSE) < 0) {
        return FALSE;
    }
    return TRUE;
}

static inline BOOL NVRAMm_Read(u32 address, u32 size, const u8 *buffer) {
    if (PXI_SendWordByFifo(PXI_FIFO_TAG_NVRAM, NVRAM_WORD_FIRST(SPI_PXI_COMMAND_NVRAM_READ, (address >> 16) & 0xff), FALSE) < 0) {
        return FALSE;
    }
    if (PXI_SendWordByFifo(PXI_FIFO_TAG_NVRAM, NVRAM_WORD(1, address & 0xffff), FALSE) < 0) {
        return FALSE;
    }
    if (PXI_SendWordByFifo(PXI_FIFO_TAG_NVRAM, NVRAM_WORD(2, size >> 16), FALSE) < 0) {
        return FALSE;
    }
    if (PXI_SendWordByFifo(PXI_FIFO_TAG_NVRAM, NVRAM_WORD(3, size & 0xffff), FALSE) < 0) {
        return FALSE;
    }
    if (PXI_SendWordByFifo(PXI_FIFO_TAG_NVRAM, NVRAM_WORD(4, (u32)buffer >> 16), FALSE) < 0) {
        return FALSE;
    }
    if (PXI_SendWordByFifo(PXI_FIFO_TAG_NVRAM, NVRAM_WORD_LAST(5, (u32)buffer & 0xffff), FALSE) < 0) {
        return FALSE;
    }
    return TRUE;
}

static inline BOOL NVRAMm_Write(u32 address, u32 size, const u8 *buffer) {
    if (PXI_SendWordByFifo(PXI_FIFO_TAG_NVRAM, NVRAM_WORD_FIRST(SPI_PXI_COMMAND_NVRAM_PW, (address >> 16) & 0xff), FALSE) < 0) {
        return FALSE;
    }
    if (PXI_SendWordByFifo(PXI_FIFO_TAG_NVRAM, NVRAM_WORD(1, address & 0xffff), FALSE) < 0) {
        return FALSE;
    }
    if (PXI_SendWordByFifo(PXI_FIFO_TAG_NVRAM, NVRAM_WORD(2, size), FALSE) < 0) {
        return FALSE;
    }
    if (PXI_SendWordByFifo(PXI_FIFO_TAG_NVRAM, NVRAM_WORD(3, (u32)buffer >> 16), FALSE) < 0) {
        return FALSE;
    }
    if (PXI_SendWordByFifo(PXI_FIFO_TAG_NVRAM, NVRAM_WORD_LAST(4, (u32)buffer & 0xffff), FALSE) < 0) {
        return FALSE;
    }
    return TRUE;
}

static inline BOOL NVRAMm_Reset(void) {
    if (PXI_SendWordByFifo(PXI_FIFO_TAG_NVRAM, NVRAM_WORD_FIRST(SPI_PXI_COMMAND_NVRAM_SR, SPI_PXI_END_BIT), FALSE) < 0) {
        return FALSE;
    }
    return TRUE;
}

static BOOL NVRAMm_ExecuteCommand(int command, u32 address, u16 size, const u8 *buffer) {
    u8 *status = data_ov062_021d0000;
    BOOL sent = FALSE;
    OSTick start;

    while (TRUE) {
        if (!sent) {
            data_ov062_021cffd8 = FALSE;
            switch (command) {
                case NVRAM_COMMAND_READ:
                    sent = NVRAMm_Read(address, size, buffer);
                    break;

                case NVRAM_COMMAND_WRITE_ENABLE:
                    sent = NVRAMm_WriteEnable();
                    break;

                case NVRAM_COMMAND_WRITE:
                    sent = NVRAMm_Write(address, size, buffer);
                    start = OS_GetTick();
                    break;

                case NVRAM_COMMAND_CHECK_ENABLED:
                case NVRAM_COMMAND_CHECK_WRITTEN:
                    sent = NVRAMm_ReadStatus(status);
                    break;

                case NVRAM_COMMAND_RESET:
                    sent = NVRAMm_Reset();
                    break;

                case NVRAM_COMMAND_WRITE_DISABLE:
                    sent = NVRAMm_WriteDisable();
                    break;
            }
        } else if (data_ov062_021cffd8 == TRUE) {
            sent = FALSE;
            if (data_ov062_021cffd4 == SPI_PXI_RESULT_SUCCESS) {
                switch (command) {
                    case NVRAM_COMMAND_READ:
                        return TRUE;

                    case NVRAM_COMMAND_WRITE_ENABLE:
                        command = NVRAM_COMMAND_CHECK_ENABLED;
                        break;

                    case NVRAM_COMMAND_WRITE:
                        command = NVRAM_COMMAND_CHECK_WRITTEN;
                        break;

                    case NVRAM_COMMAND_CHECK_ENABLED:
                    case NVRAM_COMMAND_CHECK_WRITTEN:
                        DC_InvalidateRange(status, 1);
                        if (command == NVRAM_COMMAND_CHECK_ENABLED) {
                            if (status[0] & NVRAM_STATUS_WRITE_ENABLED) {
                                command = NVRAM_COMMAND_WRITE;
                            } else {
                                return FALSE;
                            }
                        } else {
                            if (!(status[0] & NVRAM_STATUS_WRITING)) {
                                return TRUE;
                            }
                            if ((status[0] & NVRAM_STATUS_ERROR) ||
                                OS_TicksToMilliSeconds(OS_GetTick() - start) > NVRAM_WRITE_TIMEOUT) {
                                command = NVRAM_COMMAND_RESET;
                            } else {
                                SVC_WaitByLoop(0x4000);
                            }
                        }
                        break;

                    case NVRAM_COMMAND_RESET:
                        return FALSE;

                    case NVRAM_COMMAND_WRITE_DISABLE:
                        return TRUE;
                }
            } else {
                return FALSE;
            }
        }
    }
}

static BOOL readNvram(u32 address, u32 size, void *dest) {
    DC_InvalidateRange(dest, size);
    while (!PXI_IsCallbackReady(PXI_FIFO_TAG_NVRAM, PXI_PROC_ARM7)) {
    }
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_NVRAM, Callback_NVRAM);
    while (TRUE) {
        if (NVRAMm_ExecuteCommand(NVRAM_COMMAND_READ, address, size, dest) == TRUE) {
            break;
        }
        SVC_WaitByLoop(NVRAM_WAIT_LOOPS);
    }
    DC_InvalidateRange(dest, size);
    return TRUE;
}

static void writeNvram(u32 address, u16 size, const void *src) {
    while (!PXI_IsCallbackReady(PXI_FIFO_TAG_NVRAM, PXI_PROC_ARM7)) {
    }
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_NVRAM, Callback_NVRAM);
    DC_StoreRange(src, size);
    while (TRUE) {
        if (NVRAMm_ExecuteCommand(NVRAM_COMMAND_WRITE_ENABLE, address, size, src) == TRUE) {
            break;
        }
        SVC_WaitByLoop(NVRAM_WAIT_LOOPS);
    }
}

static BOOL verify(const void *data, u32 address, u32 size, void *buffer) {
    if (!readNvram(address, size, buffer)) {
        return FALSE;
    }
    return memcmp(data, buffer, size) == 0 ? TRUE : FALSE;
}

static BOOL writeDisable(void) {
    while (!PXI_IsCallbackReady(PXI_FIFO_TAG_NVRAM, PXI_PROC_ARM7)) {
    }
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_NVRAM, Callback_NVRAM);
    while (TRUE) {
        if (NVRAMm_ExecuteCommand(NVRAM_COMMAND_WRITE_DISABLE, 0, 0, NULL) == TRUE) {
            break;
        }
        SVC_WaitByLoop(NVRAM_WAIT_LOOPS);
    }
    return TRUE;
}

static void Callback_NVRAM(PXIFifoTag tag, u32 data, BOOL error) {
    data_ov062_021cffd4 = data & SPI_PXI_RESULT_DATA_MASK;
    data_ov062_021cffd8 = TRUE;
    if (error) {
        data_ov062_021cffd4 = 0xff;
    }
    (void)data_ov062_021cffd4;
}

u8 *DWCi_BACKUPlConvWifiInfo(const DWCWiFiInfo *info) {
    u64 id = info->notAttestedUserId;

    MI_CpuCopy8(info, &Wifi[0], 5);
    Wifi[5] = ((info->attestedUserId >> 40) & 7) | ((id & 0x1f) << 3);
    id >>= 5;
    MI_CpuCopy8(&id, &Wifi[6], 4);
    Wifi[10] = ((id >> 32) & 0x3f) | ((info->pass & 3) << 6);
    Wifi[11] = info->pass >> 2;
    MI_CpuCopy8(&info->randomHistory, &Wifi[12], 2);
    return Wifi;
}

u8 *DWCi_BACKUPlGetWifi(void) {
    return Wifi;
}
