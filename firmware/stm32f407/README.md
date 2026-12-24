# STM32F407 滚球平衡与步进控制固件

基于 STM32F407 的 STM32CubeMX + HAL 工程，在 Keil MDK-ARM 下编译。程序完成“视觉误差输入 → 滤波 → PID/加速度前馈 → Emm_V5 步进电机位置指令”的滚球平衡控制，并保留一组由长按触发的电机动作序列。

## 功能与接线

- **视觉串口 USART2**：`PD6` 作为 RX，115200 8N1；收到数据后更新 `ball_error_mm` 与 `vision_ready`。
- **步进驱动串口 USART3**：`PB10` TX / `PB11` RX，115200 8N1，DMA 收发，协议来自 `Emm_V5`。
- **按键 PA0**：内部/外部下拉，按下为高电平；长按在平衡模式与空闲序列之间切换。
- **LED PB2**：亮表示平衡控制运行中。
- **控制周期**：主循环 40 ms；位置平衡 PID 参数集中在 `Src/main.c` 顶部宏定义中，包含死区、近零分区增益、速度/加速度前馈和每周期位置增量限幅。

## 文件

```text
Src/main.c             滚球平衡 PID、视觉滤波、按键与电机序列
Src/Emm_V5.c / Inc/Emm_V5.h   Emm_V5 步进驱动器串口协议
Src/usart.c             USART2 视觉输入与 USART3 步进驱动串口
Src/stm32f4xx_it.c      串口/视觉数据中断处理
Src/  Inc/              STM32F4 外设初始化与 HAL 配置
Drivers/                STM32F4 HAL、CMSIS 与设备头文件
MDK-ARM/                Keil MDK-ARM 工程
STM32F407_UART_CMD.ioc  STM32CubeMX 配置文件
```

## 编译

1. 安装 Keil MDK-ARM 与 STM32F4 器件支持包。
2. 打开 `MDK-ARM/STM32F407_UART_CMD.uvprojx`，编译并下载。

构建输出（`MDK-ARM/STM32F407_UART_CMD/`）、J-Link 日志、调试器 GUI 配置和 Keil 本地用户设置没有提交；仓库只保留源码与工程配置。本次整理未重新编译或烧录验证。
