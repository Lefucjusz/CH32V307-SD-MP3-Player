#pragma once

#include <ch32v30x.h>
#include <stddef.h>
#include <stdint.h>

#define SPI_HANDLE SPI1

void spi_init(void);

int spi_transmit_receive_byte(uint8_t *rx_data, uint8_t tx_data);
int spi_transmit_receive(void *rxbuf, const void *txbuf, size_t size);
