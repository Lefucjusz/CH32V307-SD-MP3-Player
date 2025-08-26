#include <ch32v30x.h>
#include <delay.h>
#include <stdbool.h>
#include <timer.h>
#include <gpio.h>
#include <i2c.h>
#include <ssd1306.h>
#include <ssd1306_fonts.h>
#include <uart.h>
#include <stdio.h>
#include <string.h>
#include <ff.h>
#include <spi.h>
#include <display.h>
#include <gui.h>
#include <player.h>

static FATFS fatfs;

void __io_putchar(char ch)
{
	while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET) {
		continue;
	}

	USART_SendData(USART1, ch);
}

int main(void)
{
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);
	SystemCoreClockUpdate();

	delay_init();
	gpio_init();
	uart_init(115200);
	spi_init();
	i2c_init(1000000, SSD1306_I2C_ADDR, I2C_REG_SIZE_8BIT);

	if (FLASH_GetUserOptionByte() & 0xc0) {
		uint8_t set = (FLASH_GetUserOptionByte() & 0b00111111) | 0b00000000;
		printf("changing program option byte data, set %x\r\n", set);
		FLASH_Unlock();
		FLASH_ProgramOptionByteData(0x1FFFF802, set);
		FLASH_Lock();
    }


	FRESULT ret = f_mount(&fatfs, "", 1);
	if (ret != FR_OK) {
		printf("Failed to mount SD card %d!\n\n", ret);
	}
	else {
		printf("SD card mounted!\n");
	}	

	display_init();
	player_init();
	gui_init();

	while (1) {
		gui_task();
		player_task();
	}
}
