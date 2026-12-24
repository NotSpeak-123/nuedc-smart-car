# 电赛智能小车 · NUEDC Smart Car

电赛智能小车的双 MCU 固件工程，包含 TI MSPM0G3507 的循迹/速度闭环控制固件，以及 STM32F407 的滚球平衡与步进电机控制固件。

## 工程组成

| 固件 | 主控 | 说明 |
| --- | --- | --- |
| [MSPM0G3507 固件](firmware/mspm0g3507/README.md) | TI MSPM0G3507 | FreeRTOS 任务框架、三模式菜单、八路灰度循迹、直线加减速、环形赛道、双轮速度闭环、OLED 与无线串口 |
| [STM32F407 固件](firmware/stm32f407/README.md) | STM32F407 | 视觉误差输入、滚球位置平衡 PID、Emm_V5 步进电机控制与长按电机序列 |

## 目录结构

```text
firmware/
├── mspm0g3507/                 # Keil uVision + SysConfig + DriverLib + FreeRTOS
│   ├── Driver/                 # 应用任务、控制算法、外设驱动
│   ├── keil/                   # Keil 工程与随工程附带的 FreeRTOS 源码
│   ├── scripts/                # MSPM0 环境配置脚本
│   ├── main.c / main.syscfg
│   └── ti_msp_dl_config.*
└── stm32f407/                  # Keil MDK-ARM + STM32F4 HAL
    ├── Drivers/                # STM32F4 HAL 与 CMSIS
    ├── Inc/  Src/              # 应用代码、外设初始化、Emm_V5 协议
    ├── MDK-ARM/                # Keil 工程与启动文件
    └── STM32F407_UART_CMD.ioc
```

## 快速开始

### MSPM0G3507

1. 安装 Keil MDK-ARM、TI MSPM0 SDK、SysConfig 和 MSPM0 器件包。
2. 在 `firmware/mspm0g3507` 中运行 `setup_mspm0_env.bat`，按提示选择本机的 MSPM0 SDK 与 SysConfig 路径，脚本会更新本机的 Keil 工程路径。
3. 打开 `keil/M0_Templant_FreeRTOS.uvprojx`，编译并下载。

### STM32F407

1. 安装 Keil MDK-ARM 和 STM32F4 器件包。
2. 打开 `MDK-ARM/STM32F407_UART_CMD.uvprojx`，编译并下载。

## 说明

- 本仓库按两份归档工作区整理，保留当前源码、工程文件及 FreeRTOS/HAL/CMSIS 依赖；不包含 `.venv`、`.pi`、`.claude`、本地 IDE 设置和 Keil 编译产物。
- 这是一次归档快照的整理：整理时未重新编译或在板子上验证。接线、引脚和比赛参数请以实际硬件与源码为准。
- `firmware/mspm0g3507` 当前是 `speed-only` 后的工作区（`Driver/` 目录布局），旧版 yaw/MPU6050 资料没有复制进来。
- 仓库未新增开源许可证；随工程附带的第三方组件遵循各自原有许可。
