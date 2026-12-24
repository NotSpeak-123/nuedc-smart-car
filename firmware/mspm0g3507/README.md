# MSPM0G3507 小车控制固件

基于 TI MSPM0G3507 的 Keil uVision + SysConfig + DriverLib + FreeRTOS 工程。当前工作区是速度闭环/循迹版本，入口不初始化姿态传感器；主要功能如下：

- **TASK2**：八路灰度循迹，带死区、方向迟滞和双段插值差速。
- **TASK4**：直线运动，按“匀加速 → 巡航 → 匀减速”运行。
- **TASK5**：环形赛道循迹，带斜坡平滑、丢线恢复、按线宽停车检测。
- **速度环**：10 ms 采样节拍、50 ms 控制周期，增量式 PID、速度滤波、目标斜坡、低速前馈与 TB6612 输出。
- **人机/外设**：SSD1306 OLED、三按键、LED、八路灰度传感器、编码器、UART0 调试口、UART2 无线串口，以及随工程放入的步进驱动源码。

## 操作

- 上电后进入 `IDLE` 菜单，OLED 显示 `Task2 / Task4 / Task5`。
- `PA18`（按钮一）：在 IDLE 菜单中切换任务。
- `PB14`（按钮二）：进入选中的任务；任务运行中再次按下会停车并返回菜单。
- `PA12`：用户按键接口（`key_read_user()`）。

任务调度：`lf_task` 20 ms；`oled_task` 100 ms；`TIMER_0` 10 ms 中断通知 `speed_loop_task`。

## 目录

```text
main.c / main.syscfg         应用入口与 SysConfig 配置
ti_msp_dl_config.*           SysConfig 生成的引脚/时钟/外设配置
Driver/task/                 菜单状态机、FreeRTOS 任务与对外接口
Driver/control/              速度环核心、TASK2/TASK4/TASK5 控制逻辑
Driver/service/              速度环 RTOS/编码器/TB6612 适配层
Driver/pid/                  速度环等 PID 实现
Driver/gray/                 八路灰度传感器驱动
Driver/encoder/              双路编码器驱动
Driver/tb6612/               TB6612 双路直流电机驱动
Driver/oled/                 SSD1306 OLED 驱动与字库
Driver/led/                  LED 与按键驱动
Driver/UART/                 UART0 驱动及调试输出
Driver/wireless/             UART2 无线串口驱动（含未加入工程的软件串口源码）
Driver/stepmotor/            Emm_V5 步进驱动源码（当前 Keil 工程未引用）
keil/                        Keil uVision 工程与 FreeRTOS 源码
scripts/                     本机 MSPM0 SDK / SysConfig 路径配置脚本
```

## 编译

1. 准备 Keil MDK-ARM、TI MSPM0 SDK、TI SysConfig、MSPM0 Keil Device Family Pack。
2. 在 `firmware/mspm0g3507` 下运行 `setup_mspm0_env.bat`，按提示填写本机的 MSPM0 SDK 与 SysConfig 目录。脚本会设置当前用户的 `MSPM0_SDK`、`SYSCONFIG` 环境变量，并更新 Keil 工程中的 SDK 路径（当前工程提交时记录的 SDK 路径是 `D:\ti\mspm0_sdk_2_11_00_07`）。
3. 打开 `keil/M0_Templant_FreeRTOS.uvprojx`，编译并下载。

> 本工程是经过多轮改写的比赛工作区。部分文件头注释可能还是旧版本引脚/结构；实际接线和编译路径以 `ti_msp_dl_config.h`、`main.syscfg`、Keil 工程及驱动源码为准。本次整理未在 Keil 中重新编译或烧录验证。
