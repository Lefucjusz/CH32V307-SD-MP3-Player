#include <ch32v30x.h>
#include <gpio.h>
#include <i2c.h>
#include <ssd1306.h>
#include <ssd1306_fonts.h>
#include <ff.h>
#include <spi.h>
#include <display.h>
#include <gui.h>
#include <player.h>

#define I2C_SPEED_HZ 1000000

int main(void)
{
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);
	SystemCoreClockUpdate();

	delay_init();
	gpio_init();
	spi_init();
	i2c_init(I2C_SPEED_HZ, SSD1306_I2C_ADDR, I2C_REG_SIZE_8BIT);
	display_init();

	FATFS fatfs;
	const FRESULT ret = f_mount(&fatfs, "", 1);
	if (ret != FR_OK) {
		ssd1306_WriteString("SD card mount failed!", Font_6x8, White);
		ssd1306_UpdateScreen();
		while (1);
	}

	player_init();
	gui_init();

	while (1) {
		gui_task();
		player_task();
	}
}
