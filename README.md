# STM32F103 DHT11 温湿度监测与声光报警系统

基于 **STM32F103C8T6** 与 **STM32F1xx HAL 库** 的嵌入式小项目：使用 DHT11 采集环境温湿度，0.96 英寸 SSD1306 OLED 实时显示，并根据温度阈值驱动四级 LED 指示灯和蜂鸣器间歇报警。工程使用 Keil MDK 5 构建（ARM Compiler 5），可通过 CMSIS-DAP / ST-Link 经 SWD 下载。

![四级温度指示与 OLED 显示效果](docs/images/demo-levels.jpg)

## 功能特性

- **温湿度采集**：DHT11 单总线传感器，每 2 秒读取一次温度、湿度。
- **OLED 显示**：通过硬件 I2C1 驱动 128×64 SSD1306 OLED，显示“当前温湿度 / 温度 / 湿度”。
- **四级声光报警**：温度越高，点亮的 LED 等级越高，蜂鸣器鸣叫越急促。
- **调试输出**：USART1（115200 8N1）重定向 `printf`，可查看 OLED 驱动层的错误信息。
- **精确延时**：DHT11 时序使用 Cortex-M3 DWT 周期计数器实现微秒级延时。
- **分层目录**：应用逻辑在 `APP/`，板级驱动与入口在 `User/`，第三方库在 `Libraries/`，Keil 工程在 `Project/`。

## 报警逻辑

| 温度范围 | 指示灯 | 蜂鸣器 |
| --- | --- | --- |
| T < 28 °C | 绿灯常亮（PA3） | 不响 |
| 28 °C ≤ T < 29 °C | 蓝灯闪烁（PA4） | 响 200 ms / 停 800 ms |
| 29 °C ≤ T < 30 °C | 黄灯闪烁（PA5） | 响 150 ms / 停 400 ms |
| T ≥ 30 °C | 红灯闪烁（PA7） | 响 100 ms / 停 150 ms |

- 表中 T 为温度整数部分（`temp_int`）。
- 指示灯为**低电平点亮**，蜂鸣器为**高电平鸣叫**。
- 28 °C 及以上时，LED 只在蜂鸣器鸣叫期间点亮，因此会与提示音同步闪烁。

演示照片中的实测数据：27.8 °C / 49.7 %（绿灯）、28.9 °C / 40.0 %（蓝灯）、29.0 °C / 49.1 %（黄灯）、30.2 °C / 58.8 %（红灯）。单张照片：[绿灯](docs/images/level1-green.jpg)、[蓝灯](docs/images/level2-blue.jpg)、[黄灯](docs/images/level3-yellow.jpg)、[红灯](docs/images/level4-red.jpg)。

## 硬件与接线

| 功能 | STM32 引脚 | 说明 |
| --- | --- | --- |
| DHT11 DATA | PB12 | 单总线数据脚 |
| OLED SCL | PB6 | I2C1_SCL |
| OLED SDA | PB7 | I2C1_SDA |
| OLED 地址 | — | 7 位地址 `0x3C` |
| 蜂鸣器 | PA8 | 高电平鸣叫 |
| 绿灯 | PA3 | 低于 28 °C |
| 蓝灯 | PA4 | 28 ~ 29 °C |
| 黄灯 | PA5 | 29 ~ 30 °C |
| 红灯 | PA7 | 30 °C 及以上 |
| USART1_TX / RX | PA9 / PA10 | 115200 8N1，`printf` 调试输出 |
| SWDIO / SWCLK | PA13 / PA14 | 下载与调试 |

- MCU：STM32F103C8T6，HSE 8 MHz × 9 = 72 MHz 系统时钟，工程按 64 KB Flash / 20 KB RAM 配置。
- 工程目标器件为 `STM32F103C8`，使用的 Flash 算法为 128 KB 版本（`STM32F10x_128.FLM`）。

## 目录结构

```text
.
├── APP/                        # 应用层
│   └── dht11_oled/
│       ├── app_dht11_oled.c    # 采集、显示与报警调度
│       └── app_dht11_oled.h
├── User/                       # 程序入口与板级驱动
│   ├── main.c / main.h         # 主循环、系统时钟配置
│   ├── stm32f1xx_it.c / .h     # 中断入口
│   ├── stm32f1xx_hal_conf.h    # HAL 配置
│   ├── system_stm32f1xx.c
│   ├── beep/                   # 蜂鸣器（PA8）
│   ├── dht11/                  # DHT11 单总线驱动（PB12）
│   ├── dwt/                    # DWT 微秒延时
│   ├── fonts/                  # OLED 汉字与 ASCII 字库
│   ├── i2c/                    # I2C1 初始化（PB6 / PB7）
│   ├── led_alarm/              # 四级温度指示灯（PA3 / PA4 / PA5 / PA7）
│   ├── oled/                   # SSD1306 OLED 驱动
│   └── usart/                  # USART1 与 printf 重定向
├── Libraries/                  # CMSIS 与 STM32F1xx HAL 库（第三方）
├── Project/                    # Keil MDK 工程
│   ├── Fire_F103.uvprojx       # 工程文件
│   ├── Fire_F103.uvoptx        # 调试器与界面选项
│   ├── Fire_F103.DHT11_OLED.sct
│   ├── Objects/                # 编译输出（已忽略，保留目录）
│   └── Listings/               # 列表文件（已忽略，保留目录）
├── docs/images/                # README 使用的演示照片
├── .gitattributes
├── .gitignore
└── README.md
```

## 快速开始

### 环境要求

- Keil MDK 5（工程使用 ARM Compiler 5，V5.06 update 7）
- `Keil.STM32F1xx_DFP` 2.3.0 设备包
- CMSIS-DAP 或 ST-Link 调试器；USB 转串口可选
- 硬件：STM32F103C8T6 最小系统板、DHT11（数据脚 PB12）、SSD1306 OLED（I2C，地址 `0x3C`）、高电平触发的蜂鸣器、红/绿/蓝/黄 LED 各一个及限流电阻

### 编译与烧录

1. 用 Keil uVision 打开 `Project/Fire_F103.uvprojx`，Target 选择 `DHT11_OLED`。
2. 点击 **Build**（F7）。目标文件生成在 `Project/Objects/`，并输出 `Fire_F103.hex`。
3. 按接线表连接调试器的 3.3 V、GND、SWDIO、SWCLK。工程默认使用 `FireDAP CMSIS-DAP`；如使用 ST-Link，请在 `Options for Target → Debug` 中切换。
4. 点击 **Download**（F8）烧录并复位。OLED 应依次显示标题“当前温湿度”、`温度: xx.xC` 和 `湿度: xx.x%`。
5. 可选：打开串口助手（115200 8N1）查看 `printf` 调试输出。

## 实现说明

主循环每 20 ms 调用一次 `Dht11_ReadAndShow()`：

1. 刷新 OLED 标题“当前温湿度”；
2. 每 2 秒调用一次 `DHT11_ReadData()`，读取成功后格式化并显示温度、湿度；
3. 调用 `Beep_Update()`，按温度整数部分选择 LED 等级与蜂鸣器节奏。

模块划分：

- `APP/dht11_oled/`：负责采集、显示与报警的应用流程；
- `User/dht11/`：GPIO 模拟单总线时序并校验数据；
- `User/oled/`、`User/i2c/`、`User/fonts/`：OLED 驱动、硬件 I2C 与字库；
- `User/beep/`、`User/led_alarm/`：蜂鸣器与 LED 执行器，按同一组温度阈值联动；
- `User/dwt/`：利用 DWT 周期计数器实现微秒级延时；
- `User/usart/`：USART1 初始化与 `fputc` 重定向。

常用可调参数：

| 参数 | 位置 | 默认值 |
| --- | --- | --- |
| DHT11 刷新周期 | `APP/dht11_oled/app_dht11_oled.c` 中的 `DHT11_REFRESH_MS` | 2000 ms |
| 温度阈值与蜂鸣节奏 | `User/beep/bsp_beep.c` | 28 / 29 / 30 °C |
| LED 分级阈值 | `User/led_alarm/bsp_led_alarm.c` | 28 / 29 / 30 °C |
| DHT11 引脚 | `User/dht11/bsp_dht11.h` | PB12 |
| 蜂鸣器引脚 | `User/beep/bsp_beep.h` | PA8 |
| LED 引脚 | `User/led_alarm/bsp_led_alarm.h` | PA3 / PA4 / PA5 / PA7 |
| I2C 引脚 | `User/i2c/bsp_i2c.c` | PB6 / PB7 |
| OLED 地址 | `User/oled/bsp_i2c_oled.h` | `0x3C` |

> 修改温度档位时，`User/beep/bsp_beep.c` 与 `User/led_alarm/bsp_led_alarm.c` 中的阈值需要同步调整。

## 注意事项

- `OLED_Init()` 会循环等待 I2C 应答；若未连接 OLED 或地址不是 `0x3C`，程序会停在初始化阶段。排查时请先确认 SCL/SDA、供电与模块地址。
- DHT11 上电后需要约 1 秒稳定时间；本工程在启动约 2 秒后首次采样。
- 报警阈值目前是固定常量，没有按键或串口在线修改功能。
- 显示的小数位来自传感器数据帧，不同批次或型号的单总线温湿度传感器的分辨率可能不同。

## 第三方代码与许可

`Libraries/CMSIS` 与 `Libraries/STM32F1xx_HAL_Driver` 分别来自 Arm CMSIS 和 ST 官方 HAL 库，部分板级驱动参考了野火（embedfire）STM32 例程的写法。这些文件保留了原有的文件头与版权声明，授权条款以各自文件为准。本仓库本身暂未添加开源许可证。
