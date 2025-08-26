#include "i2s.h"
#include <ch32v30x.h>

#define I2S_HANDLE SPI2
#define I2S_DMA_IRQ_CHANNEL DMA1_Channel5_IRQn
#define I2S_DMA_RCC RCC_AHBPeriph_DMA1
#define I2S_DMA_TX_CHANNEL DMA1_Channel5

void i2s_tx_init(const void *buffer, size_t size, uint32_t sample_rate)
{
    I2S_InitTypeDef i2s_cfg = {
        .I2S_AudioFreq = sample_rate,
        .I2S_CPOL = I2S_CPOL_High,
        .I2S_DataFormat = I2S_DataFormat_16b,
        .I2S_MCLKOutput = I2S_MCLKOutput_Disable,
        .I2S_Mode = I2S_Mode_MasterTx,
        .I2S_Standard = I2S_Standard_Phillips
    };

    DMA_InitTypeDef dma_cfg = {
        .DMA_BufferSize = size,
        .DMA_DIR = DMA_DIR_PeripheralDST,
        .DMA_M2M = DMA_M2M_Disable,
        .DMA_MemoryBaseAddr = (uint32_t)buffer,
        .DMA_MemoryDataSize = DMA_MemoryDataSize_HalfWord,
        .DMA_MemoryInc = DMA_MemoryInc_Enable,
        .DMA_Mode = DMA_Mode_Circular,
        .DMA_PeripheralBaseAddr = (uint32_t)&I2S_HANDLE->DATAR,
        .DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord,
        .DMA_PeripheralInc = DMA_PeripheralInc_Disable,
        .DMA_Priority = DMA_Priority_Low
    };

    NVIC_InitTypeDef nvic_cfg = {
        .NVIC_IRQChannel = I2S_DMA_IRQ_CHANNEL,
        .NVIC_IRQChannelPreemptionPriority = 2,
        .NVIC_IRQChannelSubPriority = 0,
        .NVIC_IRQChannelCmd = ENABLE
    };

    /* Enable clock for SPI2 (used as I2S here), enable Tx DMA, enable SPI2 module */
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_SPI2, ENABLE);
    I2S_Init(I2S_HANDLE, &i2s_cfg);
    SPI_I2S_DMACmd(I2S_HANDLE, SPI_I2S_DMAReq_Tx, ENABLE);
    I2S_Cmd(I2S_HANDLE, ENABLE);

    /* Enable clock for DMA1, configure channel 5 used for SPI2 Tx */
    RCC_AHBPeriphClockCmd(I2S_DMA_RCC, ENABLE);
    DMA_DeInit(I2S_DMA_TX_CHANNEL);
    DMA_Init(I2S_DMA_TX_CHANNEL, &dma_cfg);

    /* Enable DMA1 channel 5 half and full transfer complete interrupt */
    DMA_ITConfig(I2S_DMA_TX_CHANNEL, DMA_IT_HT | DMA_IT_TC, ENABLE);

    /* Enable DMA1 channel 5 interrupt in NVIC */
    NVIC_Init(&nvic_cfg);
}


void i2s_tx_start(void)
{
    DMA_Cmd(I2S_DMA_TX_CHANNEL, ENABLE);
}

void i2s_tx_stop(void)
{
    DMA_Cmd(I2S_DMA_TX_CHANNEL, DISABLE);
}
