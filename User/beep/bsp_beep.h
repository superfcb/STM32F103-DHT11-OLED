#ifndef __BSP_BEEP_H__
#define __BSP_BEEP_H__

#include "main.h"

/* 蜂鸣器引脚：PA8，高电平鸣叫 */
#define BEEP_Pin        GPIO_PIN_8
#define BEEP_Port       GPIOA

/* 函数声明 */
void BEEP_GPIO_Config(void);
void Beep_Update(uint8_t temp);

/* 控制宏 */
#define BEEP_ON() \
    HAL_GPIO_WritePin(BEEP_Port, BEEP_Pin, GPIO_PIN_SET)

#define BEEP_OFF() \
    HAL_GPIO_WritePin(BEEP_Port, BEEP_Pin, GPIO_PIN_RESET)

#endif
