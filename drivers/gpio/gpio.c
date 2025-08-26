#include "gpio.h"

void gpio_init(void)
{
    GPIO_InitTypeDef gpio_cfg = {0};
    EXTI_InitTypeDef exti_cfg = {0};
    NVIC_InitTypeDef nvic_cfg = {0};

    /* Enable clock for all used ports */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB | RCC_APB2Periph_GPIOE | RCC_APB2Periph_AFIO, ENABLE);

    /* Configure debug UART GPIO */
    gpio_cfg.GPIO_Pin = GPIO_USART_TX_PIN;
    gpio_cfg.GPIO_Mode = GPIO_Mode_AF_PP;
    gpio_cfg.GPIO_Speed = GPIO_Speed_10MHz;
    GPIO_Init(GPIO_USART_PORT, &gpio_cfg);

    /* Configure I2C GPIO */
    gpio_cfg.GPIO_Pin = GPIO_I2C_SDA_PIN | GPIO_I2C_SCL_PIN;
    gpio_cfg.GPIO_Mode = GPIO_Mode_AF_OD;
    GPIO_Init(GPIO_I2C_PORT, &gpio_cfg);

    /* Configure SPI GPIO */
    gpio_cfg.GPIO_Pin = GPIO_SPI_SCK_PIN | GPIO_SPI_MOSI_PIN;
    gpio_cfg.GPIO_Mode = GPIO_Mode_AF_PP;
    gpio_cfg.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIO_SPI_PORT, &gpio_cfg);

    gpio_cfg.GPIO_Pin = GPIO_SPI_MISO_PIN;
    gpio_cfg.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIO_SPI_PORT, &gpio_cfg);

    gpio_cfg.GPIO_Pin = GPIO_SPI_CS_PIN;
    gpio_cfg.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_Init(GPIO_SPI_PORT, &gpio_cfg);
    GPIO_WriteBit(GPIO_SPI_PORT, GPIO_SPI_CS_PIN, Bit_SET);

    /* Configure I2S GPIO */
    gpio_cfg.GPIO_Pin = GPIO_I2S_WS_PIN | GPIO_I2S_CK_PIN | GPIO_I2S_SD_PIN;
    gpio_cfg.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIO_I2S_PORT, &gpio_cfg);

    /* Configure button GPIO */
    gpio_cfg.GPIO_Pin = GPIO_BUTTON_ENTER_PIN | GPIO_BUTTON_UP_PIN | GPIO_BUTTON_DOWN_PIN | GPIO_BUTTON_LEFT_PIN | GPIO_BUTTON_RIGHT_PIN;
    gpio_cfg.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(GPIO_BUTTON_PORT, &gpio_cfg);

    /* Configure EXTI for buttons */
    GPIO_EXTILineConfig(GPIO_BUTTON_PORT_SOURCE, GPIO_BUTTON_ENTER_PIN_SOURCE);
    GPIO_EXTILineConfig(GPIO_BUTTON_PORT_SOURCE, GPIO_BUTTON_UP_PIN_SOURCE);
    GPIO_EXTILineConfig(GPIO_BUTTON_PORT_SOURCE, GPIO_BUTTON_DOWN_PIN_SOURCE);
    GPIO_EXTILineConfig(GPIO_BUTTON_PORT_SOURCE, GPIO_BUTTON_LEFT_PIN_SOURCE);
    GPIO_EXTILineConfig(GPIO_BUTTON_PORT_SOURCE, GPIO_BUTTON_RIGHT_PIN_SOURCE);
    exti_cfg.EXTI_Line = GPIO_BUTTON_ENTER_PIN | GPIO_BUTTON_UP_PIN | GPIO_BUTTON_DOWN_PIN | GPIO_BUTTON_LEFT_PIN | GPIO_BUTTON_RIGHT_PIN;
    exti_cfg.EXTI_Mode = EXTI_Mode_Interrupt;
    exti_cfg.EXTI_Trigger = EXTI_Trigger_Falling;
    exti_cfg.EXTI_LineCmd = ENABLE;
    EXTI_Init(&exti_cfg);

    /* Configure EXTI in NVIC */
    nvic_cfg.NVIC_IRQChannel = EXTI15_10_IRQn;
    nvic_cfg.NVIC_IRQChannelPreemptionPriority = 1;
    nvic_cfg.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&nvic_cfg);
}
