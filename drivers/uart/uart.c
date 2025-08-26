#include "uart.h"
#include <ch32v30x.h>
#include <stddef.h>

void uart_init(uint32_t baudrate)
{
    USART_InitTypeDef uart_cfg = {
        .USART_BaudRate = baudrate,
        .USART_HardwareFlowControl = USART_HardwareFlowControl_None,
        .USART_Mode = USART_Mode_Tx,
        .USART_Parity = USART_Parity_No,
        .USART_StopBits = USART_StopBits_1,
        .USART_WordLength = USART_WordLength_8b
    };

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);

    USART_Init(USART1, &uart_cfg);
    USART_Cmd(USART1, ENABLE);
}
