# Car_project —— STM32 蓝牙遥控避障小车

基于 **STM32F103C8T6 + FreeRTOS** 的多功能小车：手机 App 通过蓝牙串口下发单字节指令，实现前进/后退/转向、超声波避障、四路循迹，并在 OLED 上显示工作状态与测距值。

---

## 1. 功能概览

| 功能 | 说明 | 实现文件 |
| --- | --- | --- |
| 蓝牙遥控 | USART1 中断逐字节接收，队列传递，7 条单字节指令 | `my_usart1.c`、`pwm.c` |
| 电机驱动 | TIM3 双路 PWM + 4 个方向 GPIO，正数前进 / 负数后退 | `pwm.c`、`tim.c` |
| 舵机云台 | TIM2_CH1 输出 50 Hz PWM，0°~180° | `my_servo.c` |
| 超声波测距 | TIM4 每 100 µs 中断计数 Echo 高电平宽度，量程约 4 m | `HCSR04.c` |
| 自动避障 | 前方 ≤20 cm 时后退→左右扫测→朝较空一侧转向 | `HCSR04.c` |
| 四路循迹 | PB0/PB1/PB10/PB11 读传感器，含左右直角转弯 | `trace.c` |
| OLED 显示 | 软件 I²C 驱动 0.96" SSD1306，显示名字与距离 | `OLED.c` |
| 软件延时 | µs 级轮询 SysTick，ms 级走 HAL | `Delay.c` |
| 任务调度 | FreeRTOS 10.3.1 + CMSIS-RTOS v2，4 个任务 + 1 个队列 | `freertos.c` |

---

## 2. 硬件平台

| 项目 | 参数 |
| --- | --- |
| MCU | STM32F103C8T6（Cortex-M3，LQFP48，64 KB Flash / 20 KB SRAM） |
| 系统时钟 | HSE 8 MHz → PLL ×9 → **72 MHz**（APB1 36 MHz，APB2 72 MHz） |
| HAL 库 | STM32Cube FW_F1 V1.8.7 |
| RTOS | FreeRTOS Kernel V10.3.1（heap_4，堆 3072 B，tick 1000 Hz） |
| 外设 | 蓝牙串口模块、TB6612/L298N 类双 H 桥、SG90 舵机、HC-SR04、4 路循迹模块、SSD1306 OLED |
| 调试 | SWD（PA13/PA14） |

### 2.1 引脚分配

| 引脚 | 功能 | 方向 / 模式 | 说明 |
| --- | --- | --- | --- |
| PA0 | TIM2_CH1 | AF_PP | 舵机 PWM，50 Hz |
| PA4 | GPIO | 推挽输出 | HC-SR04 **Trig** |
| PA5 | GPIO | 下拉输入 | HC-SR04 **Echo**（同时被 TIM4 中断采样计数） |
| PA6 | TIM3_CH1 | AF_PP | **右**电机 PWM（B 通道） |
| PA7 | TIM3_CH2 | AF_PP | **左**电机 PWM（A 通道） |
| PA9 / PA10 | USART1_TX / RX | AF_PP / 输入 | 蓝牙模块，**9600 8-N-1** |
| PA11 / PA12 | GPIO | 开漏输出 + 上拉 | OLED **SCL / SDA**（软件 I²C） |
| PA13 / PA14 | SWDIO / SWCLK | Serial Wire | 下载调试 |
| PB0 | GPIO | 上拉输入 | 循迹 X1 |
| PB1 | GPIO | 上拉输入 | 循迹 X2（最左） |
| PB10 | GPIO | 上拉输入 | 循迹 X3 |
| PB11 | GPIO | 上拉输入 | 循迹 X4（最右） |
| PB5 | GPIO | 推挽输出 | AIN2 |
| PB6 | GPIO | 推挽输出 | AIN1 |
| PB7 | GPIO | 推挽输出 | BIN1 |
| PB8 | GPIO | 推挽输出 | BIN2 |

> 电机逻辑：`AIN1/AIN2` 控制左轮方向、`BIN1/BIN2` 控制右轮方向，PWM 调速；`Set_Speed(左, 右)`，数值范围约 `-7199 ~ 7199`。

---

## 3. 外设配置要点

### 3.1 定时器

| 定时器 | 配置 | 结果 | 用途 |
| --- | --- | --- | --- |
| TIM1 | 1 ms 更新中断 | HAL 时基 | `HAL_IncTick()`（`stm32f1xx_hal_timebase_tim.c`） |
| TIM2 | PSC 719，ARR 1999 | **50 Hz**，1 计数 = 10 µs | 舵机：`50` → 0.5 ms（0°），`250` → 2.5 ms（180°） |
| TIM3 | PSC 0，ARR 7199 | **10 kHz** | 电机 PWM，占空比 = CCR / 7200 |
| TIM4 | PSC 0，ARR 7199 | **100 µs** 中断 | 超声波 Echo 高电平计时，中断优先级 6 |

```c
// 舵机角度 → 比较值：0°→50，90°→150，180°→250
uint32_t my_pulse = (Angle * 200 / 180) + 50;
__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, my_pulse);
