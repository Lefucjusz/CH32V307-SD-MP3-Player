#pragma once

#include <stdint.h>

void uart_init(uint32_t baudrate);

int _write(int fd, char *buf, int size);
