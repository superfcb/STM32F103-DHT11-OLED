#include "dht11_oled/app_dht11_oled.h"
#include "dht11/bsp_dht11.h"
#include "oled/bsp_i2c_oled.h"
#include "beep/bsp_beep.h"

#define DHT11_REFRESH_MS    2000U

static DHT11_DATA_TYPEDEF dht11_data = {0};
static uint32_t dht_refresh_tick = 0;

/**
 * @brief  采集 DHT11 温湿度、刷新 OLED 显示，并更新声光报警
 * @note   由主循环反复调用；DHT11 每 2 秒采样一次，报警状态每次都刷新
 */
void Dht11_ReadAndShow(void)
{
    /* 标题：当前温湿度（16x16 汉字库索引 0~4） */
    OLED_ShowChinese_F16X16(0, 0, 0);
    OLED_ShowChinese_F16X16(0, 1, 1);
    OLED_ShowChinese_F16X16(0, 2, 2);
    OLED_ShowChinese_F16X16(0, 3, 3);
    OLED_ShowChinese_F16X16(0, 4, 4);

    /* ---------- DHT11 每 2 秒刷新一次 ---------- */
    if (HAL_GetTick() - dht_refresh_tick >= DHT11_REFRESH_MS)
    {
        dht_refresh_tick = HAL_GetTick();

        if (DHT11_ReadData(&dht11_data) == HAL_OK)
        {
            char temp_str[10];
            char humi_str[10];

            snprintf(temp_str, sizeof(temp_str), "%2d.%1dC",
                     dht11_data.temp_int,
                     dht11_data.temp_deci);
            snprintf(humi_str, sizeof(humi_str), "%2d.%1d%%",
                     dht11_data.humi_int,
                     dht11_data.humi_deci);

            /* 温度：温 度 : xx.xC */
            OLED_ShowChinese_F16X16(1, 0, 2);
            OLED_ShowChinese_F16X16(1, 1, 4);
            OLED_ShowString_F8X16(1, 4, (uint8_t *)":");
            OLED_ShowString_F8X16(1, 6, (uint8_t *)temp_str);

            /* 湿度：湿 度 : xx.x% */
            OLED_ShowChinese_F16X16(2, 0, 3);
            OLED_ShowChinese_F16X16(2, 1, 4);
            OLED_ShowString_F8X16(2, 4, (uint8_t *)":");
            OLED_ShowString_F8X16(2, 6, (uint8_t *)humi_str);
        }
    }

    /* 根据当前温度更新蜂鸣器鸣叫节奏和对应等级 LED */
    Beep_Update(dht11_data.temp_int);
}
