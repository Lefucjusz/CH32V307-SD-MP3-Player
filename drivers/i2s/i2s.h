#pragma once

#include <stddef.h>
#include <stdint.h>

void i2s_tx_init(const void *buffer, size_t size, uint32_t sample_rate);

void i2s_tx_start(void);
void i2s_tx_stop(void);
