// ДЗ 4.1: UART-комунікація між мікроконтролерами — сторона STM32F411 "Black Pill".
//   Кнопка KEY на STM32 (PA0)  -> по UART відправляємо 'T' -> ESP32 перемикає свій світлодіод.
//   ESP32 надсилає 'T'          -> STM32 перемикає вбудований світлодіод (PC13).
//
// USART2: PA2 = TX -> ESP32 GPIO18 (RX), PA3 = RX <- ESP32 GPIO17 (TX), GND — спільна.
// Кнопка KEY і світлодіод PC13 вже є на платі — нічого підключати не треба.

#include "stm32f4xx_hal.h"
#include <stdbool.h>

#define LED_PORT GPIOC
#define LED_PIN GPIO_PIN_13 // вбудований синій LED, світиться при LOW
#define BTN_PORT GPIOA
#define BTN_PIN GPIO_PIN_0 // кнопка KEY, замикає на GND

#define CMD_TOGGLE 'T'
#define DEBOUNCE_MS 50

UART_HandleTypeDef huart2;

static uint8_t rx_byte;
static volatile bool g_toggle = false;     // прийшла команда від ESP32
static volatile bool g_btn_event = false;  // переривання від кнопки
static volatile uint32_t g_btn_time = 0;

static void GPIO_Init(void)
{
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();

    GPIO_InitTypeDef g = {0};

    // LED PC13
    HAL_GPIO_WritePin(LED_PORT, LED_PIN, GPIO_PIN_SET); // вимкнений
    g.Pin = LED_PIN;
    g.Mode = GPIO_MODE_OUTPUT_PP;
    g.Pull = GPIO_NOPULL;
    g.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(LED_PORT, &g);

    // Кнопка KEY PA0: переривання на натискання (спадаючий фронт), підтяжка вгору
    g.Pin = BTN_PIN;
    g.Mode = GPIO_MODE_IT_FALLING;
    g.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(BTN_PORT, &g);
    HAL_NVIC_SetPriority(EXTI0_IRQn, 2, 0);
    HAL_NVIC_EnableIRQ(EXTI0_IRQn);

    // USART2: PA2 = TX, PA3 = RX
    g.Pin = GPIO_PIN_2 | GPIO_PIN_3;
    g.Mode = GPIO_MODE_AF_PP;
    g.Pull = GPIO_PULLUP;
    g.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    g.Alternate = GPIO_AF7_USART2;
    HAL_GPIO_Init(GPIOA, &g);
}

static void UART2_Init(void)
{
    __HAL_RCC_USART2_CLK_ENABLE();

    huart2.Instance = USART2;
    huart2.Init.BaudRate = 115200;
    huart2.Init.WordLength = UART_WORDLENGTH_8B;
    huart2.Init.StopBits = UART_STOPBITS_1;
    huart2.Init.Parity = UART_PARITY_NONE;
    huart2.Init.Mode = UART_MODE_TX_RX;
    huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart2.Init.OverSampling = UART_OVERSAMPLING_16;
    HAL_UART_Init(&huart2);

    HAL_NVIC_SetPriority(USART2_IRQn, 1, 0);
    HAL_NVIC_EnableIRQ(USART2_IRQn);

    HAL_UART_Receive_IT(&huart2, &rx_byte, 1); // чекаємо байт у перериванні
}

int main(void)
{
    HAL_Init();
    GPIO_Init();
    UART2_Init();

    uint32_t last_press = 0;

    while (1)
    {
        // 1) Команда від ESP32 -> перемкнути світлодіод
        if (g_toggle)
        {
            g_toggle = false;
            HAL_GPIO_TogglePin(LED_PORT, LED_PIN);
        }

        // 2) Кнопка -> команда на ESP32 (антидребезг: не частіше ніж раз на DEBOUNCE_MS
        //    і лише якщо кнопка досі натиснута)
        if (g_btn_event)
        {
            g_btn_event = false;
            if (g_btn_time - last_press >= DEBOUNCE_MS &&
                HAL_GPIO_ReadPin(BTN_PORT, BTN_PIN) == GPIO_PIN_RESET)
            {
                last_press = g_btn_time;
                uint8_t cmd = CMD_TOGGLE;
                HAL_UART_Transmit(&huart2, &cmd, 1, 10);
            }
        }
    }
}

extern "C"
{
    void SysTick_Handler(void)
    {
        HAL_IncTick();
    }

    void USART2_IRQHandler(void)
    {
        HAL_UART_IRQHandler(&huart2);
    }

    void EXTI0_IRQHandler(void)
    {
        HAL_GPIO_EXTI_IRQHandler(BTN_PIN);
    }

    // Натиснули кнопку — лише запам'ятовуємо подію і час
    void HAL_GPIO_EXTI_Callback(uint16_t pin)
    {
        if (pin == BTN_PIN)
        {
            g_btn_time = HAL_GetTick();
            g_btn_event = true;
        }
    }

    // Прийшов байт від ESP32
    void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
    {
        if (huart->Instance == USART2)
        {
            if (rx_byte == CMD_TOGGLE)
            {
                g_toggle = true;
            }
            HAL_UART_Receive_IT(&huart2, &rx_byte, 1); // чекаємо наступний байт
        }
    }

    // Після помилки (наприклад, шум на лінії) — знову чекаємо байт
    void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
    {
        if (huart->Instance == USART2)
        {
            HAL_UART_Receive_IT(&huart2, &rx_byte, 1);
        }
    }
}
