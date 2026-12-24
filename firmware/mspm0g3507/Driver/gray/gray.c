/**
 * @file    gray.c
 * @brief   八路灰度循迹传感器驱动 (SysConfig 管理引脚)
 */

#include "gray/gray.h"
#include "ti_msp_dl_config.h"
#include "UART/uart0.h"
#include <stdio.h>

/* 通道定义来自 SysConfig 的 GPIO_GRAY_SENSOR */

uint8_t gray_read(void)
{
    uint8_t v = 0;
    if (!(DL_GPIO_readPins(GPIO_GRAY_SENSOR_CH1_PORT,
                           GPIO_GRAY_SENSOR_CH1_PIN))) v |= 0x01;
    if (!(DL_GPIO_readPins(GPIO_GRAY_SENSOR_CH2_PORT,
                           GPIO_GRAY_SENSOR_CH2_PIN))) v |= 0x02;
    if (!(DL_GPIO_readPins(GPIO_GRAY_SENSOR_CH3_PORT,
                           GPIO_GRAY_SENSOR_CH3_PIN))) v |= 0x04;
    if (!(DL_GPIO_readPins(GPIO_GRAY_SENSOR_CH4_PORT,
                           GPIO_GRAY_SENSOR_CH4_PIN))) v |= 0x08;
    if (!(DL_GPIO_readPins(GPIO_GRAY_SENSOR_CH5_PORT,
                           GPIO_GRAY_SENSOR_CH5_PIN))) v |= 0x10;
    if (!(DL_GPIO_readPins(GPIO_GRAY_SENSOR_CH6_PORT,
                           GPIO_GRAY_SENSOR_CH6_PIN))) v |= 0x20;
    if (!(DL_GPIO_readPins(GPIO_GRAY_SENSOR_CH7_PORT,
                           GPIO_GRAY_SENSOR_CH7_PIN))) v |= 0x40;
    if (!(DL_GPIO_readPins(GPIO_GRAY_SENSOR_CH8_PORT,
                           GPIO_GRAY_SENSOR_CH8_PIN))) v |= 0x80;
    return ~v;  /* 取反: 白=1 黑=0 */
}

uint8_t gray_get_ch(uint8_t ch)
{
    if (ch < 1 || ch > 8) return 0;
    return (gray_read() >> (ch - 1)) & 0x01;
}

void gray_print(void)
{
    uint8_t s = gray_read();
    char b[12];
    snprintf(b, sizeof(b), "%d%d%d%d%d%d%d%d\r\n",
        (s>>7)&1,(s>>6)&1,(s>>5)&1,(s>>4)&1,
        (s>>3)&1,(s>>2)&1,(s>>1)&1,(s>>0)&1);
    uart0_sendStr(b);
}
