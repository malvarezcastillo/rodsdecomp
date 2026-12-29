#include "nitro/spi/ARM7/pm.h"

void PMi_ReturnResult(u16 command, u16 result, BOOL err)
{
    u32 data = PMi_MakeResult(command, result);

    while (PXI_SendWordByFifo(PXI_FIFO_TAG_PM, data, err) < 0) {
    }
}

void PMi_SendPxiCommand(u16 command, u16 data)
{
    u32 pxi_send_data = ((command << SPI_PXI_RESULT_COMMAND_SHIFT) & SPI_PXI_RESULT_COMMAND_MASK) | (data & SPI_PXI_RESULT_DATA_MASK);

    while (PXI_SendWordByFifo(PXI_FIFO_TAG_PM, pxi_send_data, FALSE) != PXI_FIFO_SUCCESS) {
    }
}
