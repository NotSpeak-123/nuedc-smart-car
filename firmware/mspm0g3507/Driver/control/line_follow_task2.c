/**
 * @file    line_follow_task2.c  TASK2 环形赛道循迹
 *
 * @brief  八路灰度循迹: 死区+方向迟滞+双段插值差速+斜坡平滑+丢线恢复.
 *         赛道: A→B 1.5m直线 → B→C 0.5m半径半圆 → C→D 1.5m直线 → D→A 半圆.
 *         正常线宽2路, A点线宽4路用于停车检测.
 *         自动停车: t≥20s 或 (t>18s 且 ≥4路黑线@A点).
 *
 * ── 可调参数区 ──
 *   所有 #define 集中于此, 注释标注了调大/调小的效果.
 */

#include "control/line_follow_task2.h"
#include "gray/gray.h"
#include "task/app_tasks.h"
#include "common/util.h"
#include "UART/uart0.h"
#include "FreeRTOS.h"
#include "task.h"
#include <stddef.h>
#include <stdio.h>

/* ═══════════════════════════════════════════════════════
 *  直线参数
 * ═══════════════════════════════════════════════════════ */
#define LF_STRAIGHT_SPEED   360     /* 直线时两轮速度 RPM          调大=圈速快 调小=更稳 */

/* ═══════════════════════════════════════════════════════
 *  弯道参数 — 双段插值
 * ═══════════════════════════════════════════════════════ */
#define LF_TURN_ENTRY       360     /* 刚入弯外轮速度 RPM          调大=入弯快 调小=入弯柔和 */
#define LF_TURN_SPEED       360     /* 急弯外轮速度 RPM            调大=弯中快 调小=更精准 */
#define LF_TURN_INNER       300     /* 缓弯内轮速度 RPM            调大=差速小弯柔和 调小=转头快 */
#define LF_INNER_MIN        80     /* 急弯内轮最低速 RPM          调大=防锁死 调小=转头更猛 */
#define LF_SHARP_THRESH     150     /* 缓弯→急弯误差分界线         调大=更晚进急弯 调小=更早进 */

/* ═══════════════════════════════════════════════════════
 *  滤波与稳定性
 * ═══════════════════════════════════════════════════════ */
#define LF_DEADBAND         60     /* 死区: ±40内直行              调大=直线更稳 调小=更灵敏 */
#define LF_HYST             80     /* 方向迟滞: >80才切换方向      调大=更坚定 调小=更灵活 */
#define LF_FILTER_SHIFT     8      /* 稳态滤波 α=1/256             调大=更钝 调小=更灵敏 */
#define LF_RAMP_UP_STEP     20     /* 加速斜坡 RPM/周期(20ms)      调大=加速快 调小=防打滑 */
#define LF_RAMP_DOWN_STEP   20     /* 减速斜坡 RPM/周期(20ms)      调大=减速快 调小=更平滑 */

/* ═══════════════════════════════════════════════════════
 *  末段差速拉大 (渐增内轮减速量拉大差速)
 * ═══════════════════════════════════════════════════════ */
#define TASK2_DIFF_START_S           16.5     /* 差速拉大起点 (秒)                调大=更晚拉大 调小=更早拉大 */
#define TASK2_DIFF_BOOST_RPM_PER_S   60     /* 内轮额外减速速率 RPM/s           调大=差速增长快 调小=更柔和 */
#define TASK2_DIFF_MAX_BOOST_RPM     120    /* 内轮额外减速上限 RPM             调大=末段转头更猛 调小=更保守 */

/* ═══════════════════════════════════════════════════════
 *  内部状态 (静态全局)
 * ═══════════════════════════════════════════════════════ */
static int32_t g_error, g_filt_err, g_last_err;
static int32_t g_cur_L, g_cur_R;
static int32_t g_turn_dir;
static bool    g_line_ok;
static TickType_t g_start_tick;    /* 速度曲线零时刻 (同 TASK5) */

/* ── 质心: 八路灰度加权平均, 返回 0~700 或 -1(丢线) ── */
static int32_t centroid(uint8_t s)
{
    int32_t sum = 0, cnt = 0;
    uint8_t m = 1;
    for (int i = 0; i < 8; i++, m <<= 1)
        if (s & m) { sum += i * 100; cnt++; }
    return (cnt == 0) ? -1 : sum / cnt;
}

/* ── 初始化 ── */
void lf_task2_init(int32_t base)
{
    (void)base;
    g_error = 0; g_filt_err = 0; g_last_err = 0;
    g_cur_L = 0; g_cur_R = 0; g_turn_dir = 0; g_line_ok = false;
    g_start_tick = xTaskGetTickCount();   /* 记录零时刻 (同 TASK5) */
}

/* ── 单步 (每 20ms 调用) ── */
void lf_task2_step(void)
{
    /* 停车检查 */
    if (app_tasks_is_stop_requested()) {
        app_tasks_set_wheel_speed_target(0, 0);
        return;
    }

    /* ── 1. 读灰度 + 质心 ── */
    uint8_t s = gray_read();
    int32_t c = centroid(s);

    /* ── 2. 丢线恢复 ── */
    if (c < 0) {
        c = (g_last_err < 0) ? 0 : 700;
        g_line_ok = false;
    } else {
        g_line_ok = true;
    }
    g_error = c - 350;
    g_last_err = g_error;

    /* ── 3. 动态低通滤波 ── */
    {
        int32_t diff = g_error - g_filt_err;
        int32_t diff_abs = util_abs_i32(diff);
        int32_t shift = (diff_abs > 120) ? 2 : LF_FILTER_SHIFT;
        g_filt_err += diff >> shift;
    }
    int32_t err = g_filt_err;
    int32_t err_abs = util_abs_i32(err);

    /* ── 4. 方向迟滞 ── */
    if (err_abs > LF_HYST) {
        g_turn_dir = (err > 0) ? 1 : -1;
    }
    if (err_abs < LF_DEADBAND && g_line_ok) {
        g_turn_dir = 0;
    }

    /* ── 5. 双段插值计算目标速度 ── */
    int32_t tgt_L, tgt_R;

    if (g_turn_dir == 0 && g_line_ok) {
        tgt_L = LF_STRAIGHT_SPEED;
        tgt_R = LF_STRAIGHT_SPEED;
    } else {
        int32_t outer, inner;
        if (err_abs <= LF_SHARP_THRESH) {
            /* 缓弯段: 外轮保持, 内轮线性递减 */
            int32_t r = LF_SHARP_THRESH - LF_DEADBAND;
            int32_t t = err_abs - LF_DEADBAND;
            if (t < 0) t = 0;
            outer = LF_TURN_ENTRY - ((LF_TURN_ENTRY - LF_TURN_SPEED) * t) / r;
            inner = LF_TURN_ENTRY - ((LF_TURN_ENTRY - LF_TURN_INNER) * t) / r;
        } else {
            /* 急弯段: 外轮保持, 内轮进一步降低 */
            int32_t r = 350 - LF_SHARP_THRESH;
            int32_t t = err_abs - LF_SHARP_THRESH;
            if (t > r) t = r;
            outer = LF_TURN_SPEED;
            inner = LF_TURN_INNER - ((LF_TURN_INNER - LF_INNER_MIN) * t) / r;
        }
        int32_t dir = g_line_ok ? g_turn_dir : ((g_last_err >= 0) ? 1 : -1);
        if (dir > 0) { tgt_L = outer; tgt_R = inner; }
        else         { tgt_L = inner; tgt_R = outer; }
    }

    /* ── 5.5 末段差速拉大 (模仿 TASK5 分阶段, 渐进增加内轮减速量) ── */
    {
        int32_t elapsed_ms = (int32_t)(xTaskGetTickCount() - g_start_tick);

        if (elapsed_ms >= TASK2_DIFF_START_S * 1000 && g_turn_dir != 0) {
            int32_t boost_elapsed = elapsed_ms - TASK2_DIFF_START_S * 1000;
            int32_t boost = (TASK2_DIFF_BOOST_RPM_PER_S * boost_elapsed) / 1000;
            if (boost > TASK2_DIFF_MAX_BOOST_RPM) boost = TASK2_DIFF_MAX_BOOST_RPM;

            /* 内轮额外减速拉大差速, 外轮保持全速 */
            if (g_turn_dir > 0) {
                tgt_R -= boost;
                if (tgt_R < LF_INNER_MIN) tgt_R = LF_INNER_MIN;
            } else {
                tgt_L -= boost;
                if (tgt_L < LF_INNER_MIN) tgt_L = LF_INNER_MIN;
            }
        }
    }

    /* ── 6. 斜坡平滑 ── */
    if (g_cur_L < tgt_L) { g_cur_L += LF_RAMP_UP_STEP; if (g_cur_L > tgt_L) g_cur_L = tgt_L; }
    else                 { g_cur_L -= LF_RAMP_DOWN_STEP; if (g_cur_L < tgt_L) g_cur_L = tgt_L; }
    if (g_cur_R < tgt_R) { g_cur_R += LF_RAMP_UP_STEP; if (g_cur_R > tgt_R) g_cur_R = tgt_R; }
    else                 { g_cur_R -= LF_RAMP_DOWN_STEP; if (g_cur_R < tgt_R) g_cur_R = tgt_R; }

    /* ── 7. 下发速度环 ── */
    app_tasks_set_wheel_speed_target(g_cur_L, -g_cur_R);
}

int32_t lf_task2_get_error(void) { return g_filt_err; }
bool lf_task2_line_detected(void) { return g_line_ok; }
