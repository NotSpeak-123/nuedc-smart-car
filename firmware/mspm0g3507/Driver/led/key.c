/**
 * @file    key.c
 * @brief   三按键检测模块 (PA12/PA18/PB14, 软件消抖)
 * @note
 *   消抖: 连续两次读到相同电平才确认状态变化
 *   按键: 一端接 GND, 另一端接 GPIO, 内部上拉, 按下=低电平=true
 */
#include "key.h"
#include "ti_msp_dl_config.h"

/* ── 用户按键 (PA12) ── */
#define KEY_PORT   GPIO_KEY_USER_PORT
#define KEY_PIN    GPIO_KEY_USER_PIN_KEY_USER_PIN

/* ── 按钮一 (PA18) ── */
#define BTN1_PORT  GPIO_BTN1_PORT
#define BTN1_PIN   GPIO_BTN1_PIN_BTN1_PIN

/* ── 按钮二 (PB14) ── */
#define BTN2_PORT  GPIO_BTN2_PORT
#define BTN2_PIN   GPIO_BTN2_PIN_BTN2_PIN

/* ── 消抖状态 ── */
static bool last_raw  = false;
static bool debounced = false;

static bool btn1_last_raw  = false;
static bool btn1_debounced = false;

static bool btn2_last_raw  = false;
static bool btn2_debounced = false;

void key_init(void)
{
    last_raw  = false;
    debounced = false;
    btn1_last_raw  = false;
    btn1_debounced = false;
    btn2_last_raw  = false;
    btn2_debounced = false;
}

bool key_read_user(void)
{
    bool raw = (DL_GPIO_readPins(KEY_PORT, KEY_PIN) == 0);
    if (raw == last_raw) {
        debounced = raw;
    }
    last_raw = raw;
    return debounced;
}

bool key_read_btn1(void)
{
    bool raw = (DL_GPIO_readPins(BTN1_PORT, BTN1_PIN) == 0);
    if (raw == btn1_last_raw) {
        btn1_debounced = raw;
    }
    btn1_last_raw = raw;
    return btn1_debounced;
}

bool key_read_btn2(void)
{
    bool raw = (DL_GPIO_readPins(BTN2_PORT, BTN2_PIN) == 0);
    if (raw == btn2_last_raw) {
        btn2_debounced = raw;
    }
    btn2_last_raw = raw;
    return btn2_debounced;
}
