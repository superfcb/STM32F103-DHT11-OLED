#include "beep/bsp_beep.h"
#include "led_alarm/bsp_led_alarm.h"
#include "main.h"

void BEEP_GPIO_Config(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();

    GPIO_InitStruct.Pin = BEEP_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

    HAL_GPIO_Init(BEEP_Port, &GPIO_InitStruct);

    /* 上电默认静音 */
    BEEP_OFF();
}

void Beep_Update(uint8_t temp)
{
    static uint32_t tick = 0;
    static uint8_t state = 0;

    uint16_t on_time = 0;
    uint16_t off_time = 0;

    /* 温度分档：低于 28°C 不鸣叫，28 / 29 / 30°C 三级鸣叫逐渐加快 */
    if (temp < 28)
    {
        BEEP_OFF();
        LED_ShowLevel(temp, 0);   /* 低于阈值时由绿灯常亮表示正常 */
        return;
    }
    else if (temp < 29)
    {
        on_time = 200;
        off_time = 800;
    }
    else if (temp < 30)
    {
        on_time = 150;
        off_time = 400;
    }
    else
    {
        on_time = 100;
        off_time = 150;
    }

    uint32_t now = HAL_GetTick();

    if (state == 0)
    {
        BEEP_ON();
        LED_ShowLevel(temp, 1);   /* 鸣叫期间点亮对应等级 LED */
        
        if (now - tick >= on_time)
        {
            tick = now;
            state = 1;
        }
    }
    else
    {
        BEEP_OFF();
        LED_ShowLevel(temp, 0);   /* 停叫期间熄灭对应等级 LED */
        
        if (now - tick >= off_time)
        {
            tick = now;
            state = 0;
        }
    }
}
