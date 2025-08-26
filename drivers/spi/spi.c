#include "spi.h"
#include <timer.h>
#include <errno.h>

#define SPI_TIMEOUT_MS 100

typedef struct
{
   timer_t timer;
} spi_ctx_t;

static spi_ctx_t ctx;

static int spi_wait_for_flag(uint32_t flag, FlagStatus status)
{
    timer_reset(&ctx.timer);

    while (1) {
        if (SPI_I2S_GetFlagStatus(SPI_HANDLE, flag) == status) {
            return 0;
        }
        if (timer_has_elapsed(&ctx.timer)) {
            return -ETIMEDOUT;
        }
    }
    
    return 0;
}

void spi_init(void) // TODO add GPIO
{
    SPI_InitTypeDef spi_cfg = {
        .SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_256,
        .SPI_CPHA = SPI_CPHA_1Edge,
        .SPI_CPOL = SPI_CPOL_Low,
        .SPI_CRCPolynomial = 7,
        .SPI_DataSize = SPI_DataSize_8b,
        .SPI_Direction = SPI_Direction_2Lines_FullDuplex,
        .SPI_FirstBit = SPI_FirstBit_MSB,
        .SPI_Mode = SPI_Mode_Master,
        .SPI_NSS = SPI_NSS_Soft
    };

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1, ENABLE);

    SPI_Init(SPI_HANDLE, &spi_cfg);
    SPI_Cmd(SPI_HANDLE, ENABLE);

    timer_init(&ctx.timer, SPI_TIMEOUT_MS);
}

int spi_transmit_receive_byte(uint8_t *rxdata, uint8_t txdata)
{
    if (rxdata == NULL) {
        return -EINVAL;
    }

    int err = spi_wait_for_flag(SPI_I2S_FLAG_TXE, SET);
    if (err) {
        return err;
    }
    SPI_I2S_SendData(SPI_HANDLE, txdata);

    err = spi_wait_for_flag(SPI_I2S_FLAG_RXNE, SET);
    if (err) {
        return err;
    }
    *rxdata = SPI_I2S_ReceiveData(SPI_HANDLE);

    return 0;
}

int spi_transmit_receive(void *rxbuf, const void *txbuf, size_t size)
{
    uint8_t *rx_ptr = rxbuf;
    const uint8_t *tx_ptr = txbuf;

    if ((rxbuf == NULL) || (txbuf == NULL)) {
        return -EINVAL;
    }

    for (size_t i = 0; i < size; ++i) {
        const int err = spi_transmit_receive_byte(&rx_ptr[i], tx_ptr[i]);
        if (err) {
            return err;
        }
    }

    return 0;
}
