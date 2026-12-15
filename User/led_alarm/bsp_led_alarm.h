#ifndef __BSP_LED_ALARM_H
#define __BSP_LED_ALARM_H

#include "main.h"

/* 温度等级指示灯引脚（低电平点亮） */
#define ALARM_LED_GPIO_Port     GPIOA
#define ALARM_LED_GREEN_Pin     GPIO_PIN_3    /* 低于 28°C */
#define ALARM_LED_BLUE_Pin      GPIO_PIN_4    /* 28 ~ 29°C */
#define ALARM_LED_YELLOW_Pin    GPIO_PIN_5    /* 29 ~ 30°C */
#define ALARM_LED_RED_Pin       GPIO_PIN_7    /* 30°C 及以上 */
#define ALARM_LED_ALL_Pins      (ALARM_LED_GREEN_Pin | ALARM_LED_BLUE_Pin | \
                                 ALARM_LED_YELLOW_Pin | ALARM_LED_RED_Pin)

void LED_Alarm_Init(void);

/**
 * @brief  按温度等级显示报警 LED
 * @param  temp        当前温度（整数部分）
 * @param  alarm_state 1 = 蜂鸣器鸣叫中，点亮对应等级 LED
 *                      0 = 蜂鸣器静音，熄灭对应等级 LED
 * @note   温度低于 28°C 时忽略 alarm_state，绿灯保持常亮
 */
void LED_ShowLevel(uint8_t temp, uint8_t alarm_state);

#endif /* __BSP_LED_ALARM_H */
