/**
 * @file    key.h
 * @brief   三按键检测模块接口 (PA12/PA18/PB14, 软件消抖)
 */
#ifndef KEY_H
#define KEY_H

#include <stdbool.h>

/** @brief 初始化所有按键消抖模块 */
void key_init(void);

/**
 * @brief  读取按键状态 (消抖后)
 * @return true=按下(低电平), false=释放(高电平)
 * @note   按键: PA12, 内部上拉, 按下低电平
 *         消抖: 连续两次读到相同电平才更新
 */
bool key_read_user(void);

/**
 * @brief  按钮一 (PA18) — 启动题目二
 * @return true=按下, false=释放
 */
bool key_read_btn1(void);

/**
 * @brief  按钮二 (PB14) — 停止/题目三
 * @return true=按下, false=释放
 */
bool key_read_btn2(void);

#endif /* KEY_H */
