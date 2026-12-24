/**
 * @file    gray.h
 * @brief   八路灰度循迹传感器驱动
 *   CH1=PB17 CH2=PB25 CH3=PA25 CH4=PA27
 *   CH5=PB24 CH6=PA22 CH7=PA15 CH8=PB18
 *   返回 0=黑线, 1=白底 (取反后), 位7=CH8 ... 位0=CH1
 */

#ifndef GRAY_H
#define GRAY_H

#include <stdint.h>

/** 读取八路灰度，1=黑线 0=白底，bit7=CH8 ... bit0=CH1 */
uint8_t gray_read(void);

/** 获取指定通道（1~8），1=黑线 */
uint8_t gray_get_ch(uint8_t ch);

/** 打印到串口（需先初始化 UART） */
void gray_print(void);

#endif
