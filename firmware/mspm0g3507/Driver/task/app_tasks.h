/**
 * @file    app_tasks.h
 * @brief   speed-only 应用层 FreeRTOS 任务与对外控制/状态接口
 */
#ifndef APP_TASKS_H
#define APP_TASKS_H

#include <stdbool.h>
#include <stdint.h>

/** @brief 应用程序模式状态机 */
typedef enum {
    APP_MODE_IDLE  = 0,  /**< 上电菜单: 三行选择 Task2/Task4/Task5 */
    APP_MODE_TASK2,       /**< 题目二: 循迹激活, OLED 显示 "Task2" + 计时 */
    APP_MODE_TASK4,       /**< 题目四: 直线运动, OLED 显示 "Task4" + 计时 */
    APP_MODE_TASK5        /**< 题目五: 预留空任务, OLED 显示 "Task5" */
} app_mode_t;

/** @brief 对外两轮速度快照；不包含 PWM/PID 等内部状态。 */
typedef struct {
    int32_t left_rpm;
    int32_t right_rpm;
    int32_t left_target_rpm;
    int32_t right_target_rpm;
    bool stopped;
} app_wheel_speed_t;


bool app_tasks_set_wheel_speed_target(int32_t left_rpm, int32_t right_rpm);
bool app_tasks_get_wheel_speed(app_wheel_speed_t *out);

/** @brief 请求全局停车：所有速度写入任务随后都将目标清零 */
void app_tasks_request_stop(void);

/** @brief 查询是否已请求全局停车 */
bool app_tasks_is_stop_requested(void);

/** @brief 清除全局停车标志（允许电机重新运转） */
void app_tasks_clear_stop_requested(void);

/** @brief 获取当前应用程序模式 */
app_mode_t app_tasks_get_mode(void);

/** @brief 设置当前应用程序模式 */
void app_tasks_set_mode(app_mode_t mode);

void app_tasks_start(void);

#endif /* APP_TASKS_H */
