/**
 * @file    line_follow_task5.h
 * @brief   TASK5 八路灰度循迹 — 死区+迟滞+双段插值差速
 */

#ifndef LINE_FOLLOW_TASK5_H
#define LINE_FOLLOW_TASK5_H

#include <stdint.h>
#include <stdbool.h>
#include "FreeRTOS.h"
#include "task.h"

/** 初始化 TASK5 循迹，传入基准速度 RPM */
void lf_task5_init(int32_t base_speed_rpm);

/** 每次调用读取灰度、计算差速并下发目标到速度环 */
void lf_task5_step(void);

/** 获取当前线偏移 (-100=极左, 0=居中, +100=极右) */
int32_t lf_task5_get_error(void);

/** 是否检测到线 */
bool lf_task5_line_detected(void);

/** 获取计时起点 tick, 0=计时尚未开始 */
TickType_t lf_task5_get_timer_tick(void);

#endif
