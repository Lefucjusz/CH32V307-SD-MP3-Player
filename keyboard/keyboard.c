#include "keyboard.h"
#include <delay.h>
#include <gpio.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#define KEYBOARD_DEBOUNCE_TIME_MS 150

typedef struct
{
	uint16_t gpio_pin;
	keyboard_buttons_t button;
} keyboard_gpio_map_t;

typedef struct
{
	void (*button_callbacks[KEYBOARD_BUTTONS_NUM])(void);
	volatile bool button_flags[KEYBOARD_BUTTONS_NUM];
	uint32_t last_tick;
} keyboard_ctx_t;

static keyboard_gpio_map_t gpio_map[KEYBOARD_BUTTONS_NUM] = {
		{.gpio_pin = GPIO_BUTTON_UP_PIN, .button = KEYBOARD_UP},
		{.gpio_pin = GPIO_BUTTON_DOWN_PIN, .button = KEYBOARD_DOWN},
		{.gpio_pin = GPIO_BUTTON_LEFT_PIN, .button = KEYBOARD_LEFT},
		{.gpio_pin = GPIO_BUTTON_RIGHT_PIN, .button = KEYBOARD_RIGHT},
		{.gpio_pin = GPIO_BUTTON_ENTER_PIN, .button = KEYBOARD_ENTER}
};

static keyboard_ctx_t ctx;

void keyboard_init(void)
{
	memset(&ctx, 0, sizeof(ctx));
}

void keyboard_attach_callback(keyboard_buttons_t button, void (*callback)(void))
{
	if ((button < 0) || (button > KEYBOARD_BUTTONS_NUM)) {
		return;
	}

	ctx.button_callbacks[button] = callback;
}

void keyboard_task(void)
{
	for (size_t i = 0; i < KEYBOARD_BUTTONS_NUM; ++i) {
		if (ctx.button_flags[i] && (ctx.button_callbacks[i] != NULL)) {
			ctx.button_callbacks[i]();
			ctx.button_flags[i] = false;
		}
	}
}

void EXTI15_10_IRQHandler(void)
{
	for (size_t i = 0; i < KEYBOARD_BUTTONS_NUM; ++i) {
		if (!EXTI_GetITStatus(gpio_map[i].gpio_pin)) {
			continue;
		}

		EXTI_ClearITPendingBit(gpio_map[i].gpio_pin);

		const uint32_t current_tick = delay_get_ticks();
		if ((current_tick - ctx.last_tick) >= KEYBOARD_DEBOUNCE_TIME_MS) {
			ctx.button_flags[gpio_map[i].button] = true;
			ctx.last_tick = current_tick;
		}
	}
}
