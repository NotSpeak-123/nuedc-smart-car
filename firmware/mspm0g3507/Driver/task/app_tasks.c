/**
 * @file    app_tasks.c
 * @brief   Speed + Line-Follow: 三模式状态机 (IDLE/TASK2/TASK4)
 *
 * @details 上电 IDLE 待机, 按钮一(PA18)→TASK2 循迹计时,
 *          按钮二(PB14)→TASK4 直线运动.
 *          lf_task(20ms): 按键+状态机+循迹, 消抖=20ms.
 *          oled_task(100ms): 纯渲染, 10FPS.
 *          控制链路:
 *          TIMER_0 (10ms) → speed_loop_task → speed_service → tb6612
 */

#include "FreeRTOS.h"
#include "task.h"
#include "ti_msp_dl_config.h"
#include "task/app_tasks.h"
#include "led/led.h"
#include "led/key.h"
#include "oled/oled.h"
#include "encoder/encoder.h"
#include "service/speed_service.h"
#include "common/util.h"
#include "UART/uart0.h"
#include "control/line_follow_task2.h"
#include "control/line_follow_task4.h"
#include "control/line_follow_task5.h"
#include "wireless/wireless.h"
#include "gray/gray.h"
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

#define SPEED_DEBUG_PRINT_ENABLE  0

/* ═══════════════════════════════════════════════════════════
 *  文件级全局 (任务间共享)
 * ═══════════════════════════════════════════════════════════ */
static TaskHandle_t g_speed_loop_task_handle = NULL;
static bool     g_stop_requested = false;
static app_mode_t g_mode = APP_MODE_IDLE;
static uint8_t    g_menu_sel = 0;  /* 菜单光标: 0=Task2, 1=Task4, 2=Task5 */

/* ── 任务运行状态 (lf_task 写, oled_task 读) ── */
static bool     g_task2_active = false;
static bool     g_task2_auto_stopped = false;
static uint32_t g_task2_tenths = 0;
static TickType_t g_task2_start_ticks = 0;
static bool     g_task4_active = false;
static bool     g_task4_auto_stopped = false;
static uint32_t g_task4_tenths = 0;
static TickType_t g_task4_start_ticks = 0;
static bool     g_task5_active = false;
static bool     g_task5_auto_stopped = false;
static uint32_t g_task5_tenths = 0;
static TickType_t g_task5_start_ticks = 0;

/* ── 按键边沿检测 ── */
static bool g_btn1_prev = false;
static bool g_btn2_prev = false;

/* ═══════════════════════════════════════════════════════════
 *  对外 API
 * ═══════════════════════════════════════════════════════════ */

bool app_tasks_set_wheel_speed_target(int32_t left_rpm, int32_t right_rpm)
{
    return speed_service_set_target(left_rpm, right_rpm);
}

bool app_tasks_get_wheel_speed(app_wheel_speed_t *out)
{
    speed_service_state_t state;
    if (out == NULL || !speed_service_get_state(&state)) return false;
    out->left_rpm = state.left_rpm;
    out->right_rpm = state.right_rpm;
    out->left_target_rpm = state.left_target_rpm;
    out->right_target_rpm = state.right_target_rpm;
    out->stopped = state.stopped;
    return true;
}

void app_tasks_request_stop(void)
{
    g_stop_requested = true;
    (void)speed_service_set_target(0, 0);
}

bool app_tasks_is_stop_requested(void)
{
    return g_stop_requested;
}

void app_tasks_clear_stop_requested(void)
{
    g_stop_requested = false;
}

app_mode_t app_tasks_get_mode(void) { return g_mode; }
void app_tasks_set_mode(app_mode_t mode) { g_mode = mode; }

/* ═══════════════════════════════════════════════════════════
 *  任务入口
 * ═══════════════════════════════════════════════════════════ */

static void led_task(void *pvParameters)
{
    (void)pvParameters;
    for (;;) { led_toggle(); vTaskDelay(pdMS_TO_TICKS(500)); }
}

static void speed_loop_task(void *pvParameters)
{
    (void)pvParameters;
    NVIC_SetPriority(TIMER_0_INST_INT_IRQN, 3);
    NVIC_ClearPendingIRQ(TIMER_0_INST_INT_IRQN);
    NVIC_EnableIRQ(TIMER_0_INST_INT_IRQN);
    DL_TimerG_startCounter(TIMER_0_INST);
    for (;;) {
        (void)ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        speed_service_step_10ms();
    }
}

/* lf_task: 20ms 周期 — 按键消抖(20ms) + 菜单选择 + 任务执行 + 停车检测 + 循迹 */
static void lf_task(void *pvParameters)
{
    (void)pvParameters;
    for (;;) {
        /* ── 按键: 20ms 消抖(1次即确认) ── */
        bool btn1_now = key_read_btn1();
        bool btn2_now = key_read_btn2();
        bool btn1_press = btn1_now && !g_btn1_prev;
        bool btn2_press = btn2_now && !g_btn2_prev;
        g_btn1_prev = btn1_now;
        g_btn2_prev = btn2_now;

        /* ── 菜单模式: 按钮一切换光标, 按钮二执行任务 ── */
        if (g_mode == APP_MODE_IDLE) {
            if (btn1_press) {
                g_menu_sel = (g_menu_sel + 1) % 3;
            }
            if (btn2_press) {
                switch (g_menu_sel) {
                case 0: /* 执行 Task2 */
                    g_mode = APP_MODE_TASK2;
                    app_tasks_clear_stop_requested();
                    g_task2_start_ticks = xTaskGetTickCount();
                    g_task2_active = true;
                    g_task2_auto_stopped = false;
                    g_task2_tenths = 0;
                    lf_task2_init(0);
                    break;
                case 1: /* 执行 Task4 */
                    g_mode = APP_MODE_TASK4;
                    app_tasks_clear_stop_requested();
                    g_task4_start_ticks = xTaskGetTickCount();
                    g_task4_active = true;
                    g_task4_auto_stopped = false;
                    g_task4_tenths = 0;
                    lf_task4_init();
                    break;
                case 2: /* 执行 Task5 */
                    g_mode = APP_MODE_TASK5;
                    app_tasks_clear_stop_requested();
                    g_task5_start_ticks = xTaskGetTickCount();
                    g_task5_active = true;
                    g_task5_auto_stopped = false;
                    g_task5_tenths = 0;
                    lf_task5_init(0);
                    break;
                }
            }
            /* 进入任务前清空屏幕并立即刷新 */
            if (btn2_press) {
                OLED_Clear();
            }
        } else {
            /* ── 任务运行中: 按钮二返回菜单 ── */
            if (btn2_press) {
                g_task2_active = false;
                g_task2_auto_stopped = false;
                g_task4_active = false;
                g_task4_auto_stopped = false;
                g_task5_active = false;
                g_task5_auto_stopped = false;
                g_mode = APP_MODE_IDLE;
                app_tasks_request_stop();
                OLED_Clear();
            }
        }

        /* ── TASK2 停车检测 ── */
        if (g_task2_active && !g_task2_auto_stopped) {
            g_task2_tenths = (uint32_t)((xTaskGetTickCount() - g_task2_start_ticks) / 100);
            if (!g_stop_requested) {
                uint8_t gray_raw = gray_read();
                uint8_t black_cnt = 0;
                for (uint8_t m = gray_raw; m != 0; m &= m - 1) black_cnt++;
                if (g_task2_tenths >= 200 ||
                    (g_task2_tenths > 180 && black_cnt >= 4)) {
                    if (g_task2_tenths > 200) g_task2_tenths = 200;
                    g_task2_auto_stopped = true;
                    app_tasks_request_stop();
                }
            } else {
                g_task2_auto_stopped = true;
            }
        }

        /* ── TASK4 停车检测 ── */
        if (g_task4_active && !g_task4_auto_stopped) {
            TickType_t tt = lf_task4_get_timer_tick();
            if (tt != 0) {
                g_task4_tenths = (uint32_t)((xTaskGetTickCount() - tt) / 100);
            }
            if (lf_task4_is_done()) {
                g_task4_auto_stopped = true;
                app_tasks_request_stop();
            }
        }

        /* ── TASK5 停车检测 ── */
        if (g_task5_active && !g_task5_auto_stopped) {
            TickType_t tt = lf_task5_get_timer_tick();
            if (tt != 0) {
                g_task5_tenths = (uint32_t)((xTaskGetTickCount() - tt) / 100);
            }
            if (!g_stop_requested) {
                if (tt != 0 && g_task5_tenths >= 300) {
                    if (g_task5_tenths > 300) g_task5_tenths = 300;
                    g_task5_auto_stopped = true;
                    app_tasks_request_stop();
                }
            } else {
                g_task5_auto_stopped = true;
            }
        }

        /* ── 循迹 ── */
        if (g_mode == APP_MODE_TASK2) {
            lf_task2_step();
        } else if (g_mode == APP_MODE_TASK4) {
            lf_task4_step();
        } else if (g_mode == APP_MODE_TASK5) {
            lf_task5_step();
        }

        vTaskDelay(pdMS_TO_TICKS(20));
    }
}

/* oled_task: 50ms 周期 — 纯渲染, 根据模式切换界面 */
static void oled_task(void *pvParameters)
{
    (void)pvParameters;
    char buf[16];
    TickType_t last_wake;

    OLED_Init();
    OLED_Clear();

    last_wake = xTaskGetTickCount();

    for (;;) {
        if (g_mode == APP_MODE_IDLE) {
            /* ── 菜单: 三行选择, 角标指示当前项 ── */
            OLED_ClearPageRange(0, 5);
            OLED_vsprint(0, 0,  16, g_menu_sel == 0 ? ">Task2" : " Task2");
            OLED_vsprint(0, 16, 16, g_menu_sel == 1 ? ">Task4" : " Task4");
            OLED_vsprint(0, 32, 16, g_menu_sel == 2 ? ">Task5" : " Task5");
            OLED_RefreshPartial(0, 5);
        } else if (g_mode == APP_MODE_TASK2) {
            OLED_ClearPageRange(0, 3);
            OLED_vsprint(0, 0, 16, "Task2");
            uint32_t sec = g_task2_tenths / 10;
            uint8_t dec  = (uint8_t)(g_task2_tenths % 10);
            snprintf(buf, sizeof(buf), "%ld.%1u s", (long)sec, dec);
            OLED_vsprint(0, 16, 16, buf);
            OLED_RefreshPartial(0, 3);
        } else if (g_mode == APP_MODE_TASK4) {
            OLED_ClearPageRange(0, 3);
            OLED_vsprint(0, 0, 16, "Task4");
            uint32_t sec = g_task4_tenths / 10;
            uint8_t dec  = (uint8_t)(g_task4_tenths % 10);
            snprintf(buf, sizeof(buf), "%ld.%1u s", (long)sec, dec);
            OLED_vsprint(0, 16, 16, buf);
            OLED_RefreshPartial(0, 3);
        } else if (g_mode == APP_MODE_TASK5) {
            OLED_ClearPageRange(0, 3);
            OLED_vsprint(0, 0, 16, "Task5");
            uint32_t sec = g_task5_tenths / 10;
            uint8_t dec  = (uint8_t)(g_task5_tenths % 10);
            snprintf(buf, sizeof(buf), "%ld.%1u s", (long)sec, dec);
            OLED_vsprint(0, 16, 16, buf);
            OLED_RefreshPartial(0, 3);
        } else if (g_mode == APP_MODE_TASK5) {
            OLED_ClearPageRange(0, 1);
            OLED_vsprint(0, 0, 16, "Task5");
            OLED_RefreshPartial(0, 1);
        }

        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(50));
    }
}

/* ═══════════════════════════════════════════════════════════
 *  无线遥测/遥控 (不变)
 * ═══════════════════════════════════════════════════════════ */

static int32_t g_pid_kp = 80;
static int32_t g_pid_ki = 50;
static int32_t g_pid_kd = 0;

static void telem_task(void *pvParameters)
{
    (void)pvParameters;
    app_wheel_speed_t ws;
    char buf[128];
    for (;;) {
        app_tasks_get_wheel_speed(&ws);
        uint8_t g = gray_read();
        snprintf(buf, sizeof(buf),
                 "L:%ld R:%ld LT:%ld RT:%ld "
                 "KP:%ld KI:%ld KD:%ld M:%d G:%02X\r\n",
                 (long)ws.left_rpm, (long)-ws.right_rpm,
                 (long)ws.left_target_rpm, (long)-ws.right_target_rpm,
                 (long)g_pid_kp, (long)g_pid_ki, (long)g_pid_kd,
                 (int)g_mode, g);
        wireless_sendStr(buf);
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}

static void wireless_cmd_task(void *pvParameters)
{
    (void)pvParameters;
    char line[32];
    int  len = 0;
    for (;;) {
        while (wireless_available()) {
            char c = (char)wireless_read();
            if (c == '\r' || c == '\n') {
                if (len > 0) {
                    line[len] = '\0';
                    int32_t kp, ki, kd;
                    if (sscanf(line, "K %d %d %d", &kp, &ki, &kd) == 3) {
                        g_pid_kp = kp; g_pid_ki = ki; g_pid_kd = kd;
                        speed_service_set_pid(kp, ki, kd);
                    }
                    len = 0;
                }
            } else if (len < (int)sizeof(line) - 1) {
                line[len++] = c;
            }
        }
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}

/* ═══════════════════════════════════════════════════════════
 *  任务创建
 * ═══════════════════════════════════════════════════════════ */

void app_tasks_start(void)
{
    if (!speed_service_init()) while (1) {}

    xTaskCreate(led_task,         "LED",      128, NULL, 1, NULL);
    xTaskCreate(speed_loop_task,  "SPD_LOOP", 512, NULL, 3, &g_speed_loop_task_handle);
    xTaskCreate(lf_task,          "LF",       512, NULL, 2, NULL);
    xTaskCreate(oled_task,        "OLED",     512, NULL, 1, NULL);
    wireless_init();
    xTaskCreate(telem_task,       "TELEM",    512, NULL, 1, NULL);
    xTaskCreate(wireless_cmd_task,"WCMD",     384, NULL, 1, NULL);

    vTaskStartScheduler();
    while (1) {}
}

/* ═══════════════════════════════════════════════════════════
 *  ISR 分发
 * ═══════════════════════════════════════════════════════════ */

void GROUP1_IRQHandler(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    if (encoder_right_int_is_pending()) encoder_right_irq_handler();
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

void TIMER_0_INST_IRQHandler(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    switch (DL_TimerG_getPendingInterrupt(TIMER_0_INST)) {
    case DL_TIMER_IIDX_ZERO:
        if (g_speed_loop_task_handle != NULL)
            vTaskNotifyGiveFromISR(g_speed_loop_task_handle, &xHigherPriorityTaskWoken);
        break;
    default: break;
    }
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

/* ═══════════════════════════════════════════════════════════
 *  FreeRTOS 钩子
 * ═══════════════════════════════════════════════════════════ */

void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    (void)xTask; (void)pcTaskName;
    while (1) {}
}

void vApplicationGetIdleTaskMemory(StaticTask_t **ppxIdleTaskTCBBuffer,
    StackType_t **ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize)
{
    static StaticTask_t xIdleTaskTCB;
    static StackType_t uxIdleTaskStack[configMINIMAL_STACK_SIZE];
    *ppxIdleTaskTCBBuffer = &xIdleTaskTCB;
    *ppxIdleTaskStackBuffer = uxIdleTaskStack;
    *pulIdleTaskStackSize = configMINIMAL_STACK_SIZE;
}

void vApplicationGetTimerTaskMemory(StaticTask_t **ppxTimerTaskTCBBuffer,
    StackType_t **ppxTimerTaskStackBuffer, uint32_t *pulTimerTaskStackSize)
{
    static StaticTask_t xTimerTaskTCB;
    static StackType_t uxTimerTaskStack[configTIMER_TASK_STACK_DEPTH];
    *ppxTimerTaskTCBBuffer = &xTimerTaskTCB;
    *ppxTimerTaskStackBuffer = uxTimerTaskStack;
    *pulTimerTaskStackSize = configTIMER_TASK_STACK_DEPTH;
}
