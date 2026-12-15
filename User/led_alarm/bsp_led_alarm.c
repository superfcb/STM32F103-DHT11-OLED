#include "led_alarm/bsp_led_alarm.h"

/**
 * @brief  初始化四级温度指示灯 GPIO
 * @note   PA3 绿灯、PA4 蓝灯、PA5 黄灯、PA7 红灯，低电平点亮
 */
void LED_Alarm_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();

    GPIO_InitStruct.Pin   = ALARM_LED_ALL_Pins;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(ALARM_LED_GPIO_Port, &GPIO_InitStruct);

    /* 上电先全部熄灭 */
    HAL_GPIO_WritePin(ALARM_LED_GPIO_Port, ALARM_LED_ALL_Pins, GPIO_PIN_SET);
}

/**
 * @brief  按温度等级显示报警 LED
 * @param  temp        当前温度（整数部分）
 * @param  alarm_state 1 = 蜂鸣器鸣叫中，点亮对应等级 LED
 *                      0 = 蜂鸣器静音，熄灭对应等级 LED
 */
void LED_ShowLevel(uint8_t temp, uint8_t alarm_state)
{
    /* 先熄灭全部等级 LED */
    HAL_GPIO_WritePin(ALARM_LED_GPIO_Port, ALARM_LED_ALL_Pins, GPIO_PIN_SET);

    /* 低于 28°C：绿灯常亮，蜂鸣器不响 */
    if (temp < 28)
    {
        HAL_GPIO_WritePin(ALARM_LED_GPIO_Port, ALARM_LED_GREEN_Pin, GPIO_PIN_RESET);
        return;
    }

    /* 28°C 及以上：仅在蜂鸣器鸣叫期间点亮对应等级 LED */
    if (!alarm_state)
    {
        return;
    }

    if (temp < 29)
    {
        HAL_GPIO_WritePin(ALARM_LED_GPIO_Port, ALARM_LED_BLUE_Pin, GPIO_PIN_RESET);
    }
    else if (temp < 30)
    {
        HAL_GPIO_WritePin(ALARM_LED_GPIO_Port, ALARM_LED_YELLOW_Pin, GPIO_PIN_RESET);
    }
    else
    {
        HAL_GPIO_WritePin(ALARM_LED_GPIO_Port, ALARM_LED_RED_Pin, GPIO_PIN_RESET);
    }
}
