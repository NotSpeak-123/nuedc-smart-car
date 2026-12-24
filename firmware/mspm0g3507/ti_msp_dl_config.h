/*
 * Copyright (c) 2023, Texas Instruments Incorporated - http://www.ti.com
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*
 *  ============ ti_msp_dl_config.h =============
 *  Configured MSPM0 DriverLib module declarations
 *
 *  DO NOT EDIT - This file is generated for the MSPM0G350X
 *  by the SysConfig tool.
 */
#ifndef ti_msp_dl_config_h
#define ti_msp_dl_config_h

#define CONFIG_MSPM0G350X
#define CONFIG_MSPM0G3507

#if defined(__ti_version__) || defined(__TI_COMPILER_VERSION__)
#define SYSCONFIG_WEAK __attribute__((weak))
#elif defined(__IAR_SYSTEMS_ICC__)
#define SYSCONFIG_WEAK __weak
#elif defined(__GNUC__)
#define SYSCONFIG_WEAK __attribute__((weak))
#endif

#include <ti/devices/msp/msp.h>
#include <ti/driverlib/driverlib.h>
#include <ti/driverlib/m0p/dl_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 *  ======== SYSCFG_DL_init ========
 *  Perform all required MSP DL initialization
 *
 *  This function should be called once at a point before any use of
 *  MSP DL.
 */


/* clang-format off */

#define POWER_STARTUP_DELAY                                                (16)


#define GPIO_HFXT_PORT                                                     GPIOA
#define GPIO_HFXIN_PIN                                             DL_GPIO_PIN_5
#define GPIO_HFXIN_IOMUX                                         (IOMUX_PINCM10)
#define GPIO_HFXOUT_PIN                                            DL_GPIO_PIN_6
#define GPIO_HFXOUT_IOMUX                                        (IOMUX_PINCM11)
#define CPUCLK_FREQ                                                     80000000
/* Defines for SYSPLL_ERR_01 Workaround */
/* Represent 1.000 as 1000 */
#define FLOAT_TO_INT_SCALE                                               (1000U)
#define FCC_EXPECTED_RATIO                                                  2000
#define FCC_UPPER_BOUND                       (FCC_EXPECTED_RATIO * (1 + 0.003))
#define FCC_LOWER_BOUND                       (FCC_EXPECTED_RATIO * (1 - 0.003))

bool SYSCFG_DL_SYSCTL_SYSPLL_init(void);


/* Defines for PWM_TB6612 */
#define PWM_TB6612_INST                                                    TIMG6
#define PWM_TB6612_INST_IRQHandler                              TIMG6_IRQHandler
#define PWM_TB6612_INST_INT_IRQN                                (TIMG6_INT_IRQn)
#define PWM_TB6612_INST_CLK_FREQ                                        80000000
/* GPIO defines for channel 0 */
#define GPIO_PWM_TB6612_C0_PORT                                            GPIOB
#define GPIO_PWM_TB6612_C0_PIN                                    DL_GPIO_PIN_26
#define GPIO_PWM_TB6612_C0_IOMUX                                 (IOMUX_PINCM57)
#define GPIO_PWM_TB6612_C0_IOMUX_FUNC                IOMUX_PINCM57_PF_TIMG6_CCP0
#define GPIO_PWM_TB6612_C0_IDX                               DL_TIMER_CC_0_INDEX
/* GPIO defines for channel 1 */
#define GPIO_PWM_TB6612_C1_PORT                                            GPIOB
#define GPIO_PWM_TB6612_C1_PIN                                    DL_GPIO_PIN_27
#define GPIO_PWM_TB6612_C1_IOMUX                                 (IOMUX_PINCM58)
#define GPIO_PWM_TB6612_C1_IOMUX_FUNC                IOMUX_PINCM58_PF_TIMG6_CCP1
#define GPIO_PWM_TB6612_C1_IDX                               DL_TIMER_CC_1_INDEX




/* Defines for QEI_ENCODER_LEFT */
#define QEI_ENCODER_LEFT_INST                                              TIMG8
#define QEI_ENCODER_LEFT_INST_IRQHandler                        TIMG8_IRQHandler
#define QEI_ENCODER_LEFT_INST_INT_IRQN                          (TIMG8_INT_IRQn)
/* Pin configuration defines for QEI_ENCODER_LEFT PHA Pin */
#define GPIO_QEI_ENCODER_LEFT_PHA_PORT                                     GPIOA
#define GPIO_QEI_ENCODER_LEFT_PHA_PIN                             DL_GPIO_PIN_26
#define GPIO_QEI_ENCODER_LEFT_PHA_IOMUX                          (IOMUX_PINCM59)
#define GPIO_QEI_ENCODER_LEFT_PHA_IOMUX_FUNC             IOMUX_PINCM59_PF_TIMG8_CCP0
/* Pin configuration defines for QEI_ENCODER_LEFT PHB Pin */
#define GPIO_QEI_ENCODER_LEFT_PHB_PORT                                     GPIOA
#define GPIO_QEI_ENCODER_LEFT_PHB_PIN                             DL_GPIO_PIN_30
#define GPIO_QEI_ENCODER_LEFT_PHB_IOMUX                           (IOMUX_PINCM5)
#define GPIO_QEI_ENCODER_LEFT_PHB_IOMUX_FUNC              IOMUX_PINCM5_PF_TIMG8_CCP1


/* Defines for TIMER_0 */
#define TIMER_0_INST                                                    (TIMG12)
#define TIMER_0_INST_IRQHandler                                TIMG12_IRQHandler
#define TIMER_0_INST_INT_IRQN                                  (TIMG12_INT_IRQn)
#define TIMER_0_INST_LOAD_VALUE                                        (799999U)



/* Defines for UART_0 */
#define UART_0_INST                                                        UART0
#define UART_0_INST_FREQUENCY                                           40000000
#define UART_0_INST_IRQHandler                                  UART0_IRQHandler
#define UART_0_INST_INT_IRQN                                      UART0_INT_IRQn
#define GPIO_UART_0_RX_PORT                                                GPIOA
#define GPIO_UART_0_TX_PORT                                                GPIOA
#define GPIO_UART_0_RX_PIN                                        DL_GPIO_PIN_11
#define GPIO_UART_0_TX_PIN                                        DL_GPIO_PIN_10
#define GPIO_UART_0_IOMUX_RX                                     (IOMUX_PINCM22)
#define GPIO_UART_0_IOMUX_TX                                     (IOMUX_PINCM21)
#define GPIO_UART_0_IOMUX_RX_FUNC                      IOMUX_PINCM22_PF_UART0_RX
#define GPIO_UART_0_IOMUX_TX_FUNC                      IOMUX_PINCM21_PF_UART0_TX
#define UART_0_BAUD_RATE                                                (115200)
#define UART_0_IBRD_40_MHZ_115200_BAUD                                      (21)
#define UART_0_FBRD_40_MHZ_115200_BAUD                                      (45)
/* Defines for UART_2 */
#define UART_2_INST                                                        UART2
#define UART_2_INST_FREQUENCY                                           40000000
#define UART_2_INST_IRQHandler                                  UART2_IRQHandler
#define UART_2_INST_INT_IRQN                                      UART2_INT_IRQn
#define GPIO_UART_2_RX_PORT                                                GPIOB
#define GPIO_UART_2_TX_PORT                                                GPIOB
#define GPIO_UART_2_RX_PIN                                        DL_GPIO_PIN_16
#define GPIO_UART_2_TX_PIN                                        DL_GPIO_PIN_15
#define GPIO_UART_2_IOMUX_RX                                     (IOMUX_PINCM33)
#define GPIO_UART_2_IOMUX_TX                                     (IOMUX_PINCM32)
#define GPIO_UART_2_IOMUX_RX_FUNC                      IOMUX_PINCM33_PF_UART2_RX
#define GPIO_UART_2_IOMUX_TX_FUNC                      IOMUX_PINCM32_PF_UART2_TX
#define UART_2_BAUD_RATE                                                  (9600)
#define UART_2_IBRD_40_MHZ_9600_BAUD                                       (260)
#define UART_2_FBRD_40_MHZ_9600_BAUD                                        (27)





/* Port definition for Pin Group LED */
#define LED_PORT                                                         (GPIOB)

/* Defines for PIN_22: GPIOB.22 with pinCMx 50 on package pin 21 */
#define LED_PIN_22_PIN                                          (DL_GPIO_PIN_22)
#define LED_PIN_22_IOMUX                                         (IOMUX_PINCM50)
/* Port definition for Pin Group GPIO_KEY_USER */
#define GPIO_KEY_USER_PORT                                               (GPIOA)

/* Defines for PIN_KEY_USER: GPIOA.12 with pinCMx 34 on package pin 5 */
#define GPIO_KEY_USER_PIN_KEY_USER_PIN                          (DL_GPIO_PIN_12)
#define GPIO_KEY_USER_PIN_KEY_USER_IOMUX                         (IOMUX_PINCM34)
/* Port definition for Pin Group GPIO_OLED_SW_I2C */
#define GPIO_OLED_SW_I2C_PORT                                            (GPIOA)

/* Defines for PIN_OLED_SDA: GPIOA.0 with pinCMx 1 on package pin 33 */
#define GPIO_OLED_SW_I2C_PIN_OLED_SDA_PIN                        (DL_GPIO_PIN_0)
#define GPIO_OLED_SW_I2C_PIN_OLED_SDA_IOMUX                       (IOMUX_PINCM1)
/* Defines for PIN_OLED_SCL: GPIOA.1 with pinCMx 2 on package pin 34 */
#define GPIO_OLED_SW_I2C_PIN_OLED_SCL_PIN                        (DL_GPIO_PIN_1)
#define GPIO_OLED_SW_I2C_PIN_OLED_SCL_IOMUX                       (IOMUX_PINCM2)
/* Port definition for Pin Group GPIO_TB6612 */
#define GPIO_TB6612_PORT                                                 (GPIOB)

/* Defines for PIN_AIN1: GPIOB.13 with pinCMx 30 on package pin 1 */
#define GPIO_TB6612_PIN_AIN1_PIN                                (DL_GPIO_PIN_13)
#define GPIO_TB6612_PIN_AIN1_IOMUX                               (IOMUX_PINCM30)
/* Defines for PIN_AIN2: GPIOB.12 with pinCMx 29 on package pin 64 */
#define GPIO_TB6612_PIN_AIN2_PIN                                (DL_GPIO_PIN_12)
#define GPIO_TB6612_PIN_AIN2_IOMUX                               (IOMUX_PINCM29)
/* Defines for PIN_BIN1: GPIOB.8 with pinCMx 25 on package pin 60 */
#define GPIO_TB6612_PIN_BIN1_PIN                                 (DL_GPIO_PIN_8)
#define GPIO_TB6612_PIN_BIN1_IOMUX                               (IOMUX_PINCM25)
/* Defines for PIN_BIN2: GPIOB.9 with pinCMx 26 on package pin 61 */
#define GPIO_TB6612_PIN_BIN2_PIN                                 (DL_GPIO_PIN_9)
#define GPIO_TB6612_PIN_BIN2_IOMUX                               (IOMUX_PINCM26)
/* Port definition for Pin Group GPIO_ENCODER_RIGHT */
#define GPIO_ENCODER_RIGHT_PORT                                          (GPIOA)

/* Defines for PIN_RIGHT_A: GPIOA.8 with pinCMx 19 on package pin 54 */
// pins affected by this interrupt request:["PIN_RIGHT_A","PIN_RIGHT_B"]
#define GPIO_ENCODER_RIGHT_INT_IRQN                             (GPIOA_INT_IRQn)
#define GPIO_ENCODER_RIGHT_INT_IIDX             (DL_INTERRUPT_GROUP1_IIDX_GPIOA)
#define GPIO_ENCODER_RIGHT_PIN_RIGHT_A_IIDX                  (DL_GPIO_IIDX_DIO8)
#define GPIO_ENCODER_RIGHT_PIN_RIGHT_A_PIN                       (DL_GPIO_PIN_8)
#define GPIO_ENCODER_RIGHT_PIN_RIGHT_A_IOMUX                     (IOMUX_PINCM19)
/* Defines for PIN_RIGHT_B: GPIOA.9 with pinCMx 20 on package pin 55 */
#define GPIO_ENCODER_RIGHT_PIN_RIGHT_B_IIDX                  (DL_GPIO_IIDX_DIO9)
#define GPIO_ENCODER_RIGHT_PIN_RIGHT_B_PIN                       (DL_GPIO_PIN_9)
#define GPIO_ENCODER_RIGHT_PIN_RIGHT_B_IOMUX                     (IOMUX_PINCM20)
/* Defines for CH1: GPIOB.17 with pinCMx 43 on package pin 14 */
#define GPIO_GRAY_SENSOR_CH1_PORT                                        (GPIOB)
#define GPIO_GRAY_SENSOR_CH1_PIN                                (DL_GPIO_PIN_17)
#define GPIO_GRAY_SENSOR_CH1_IOMUX                               (IOMUX_PINCM43)
/* Defines for CH2: GPIOB.25 with pinCMx 56 on package pin 27 */
#define GPIO_GRAY_SENSOR_CH2_PORT                                        (GPIOB)
#define GPIO_GRAY_SENSOR_CH2_PIN                                (DL_GPIO_PIN_25)
#define GPIO_GRAY_SENSOR_CH2_IOMUX                               (IOMUX_PINCM56)
/* Defines for CH3: GPIOA.25 with pinCMx 55 on package pin 26 */
#define GPIO_GRAY_SENSOR_CH3_PORT                                        (GPIOA)
#define GPIO_GRAY_SENSOR_CH3_PIN                                (DL_GPIO_PIN_25)
#define GPIO_GRAY_SENSOR_CH3_IOMUX                               (IOMUX_PINCM55)
/* Defines for CH4: GPIOA.27 with pinCMx 60 on package pin 31 */
#define GPIO_GRAY_SENSOR_CH4_PORT                                        (GPIOA)
#define GPIO_GRAY_SENSOR_CH4_PIN                                (DL_GPIO_PIN_27)
#define GPIO_GRAY_SENSOR_CH4_IOMUX                               (IOMUX_PINCM60)
/* Defines for CH5: GPIOB.24 with pinCMx 52 on package pin 23 */
#define GPIO_GRAY_SENSOR_CH5_PORT                                        (GPIOB)
#define GPIO_GRAY_SENSOR_CH5_PIN                                (DL_GPIO_PIN_24)
#define GPIO_GRAY_SENSOR_CH5_IOMUX                               (IOMUX_PINCM52)
/* Defines for CH6: GPIOA.22 with pinCMx 47 on package pin 18 */
#define GPIO_GRAY_SENSOR_CH6_PORT                                        (GPIOA)
#define GPIO_GRAY_SENSOR_CH6_PIN                                (DL_GPIO_PIN_22)
#define GPIO_GRAY_SENSOR_CH6_IOMUX                               (IOMUX_PINCM47)
/* Defines for CH7: GPIOA.15 with pinCMx 37 on package pin 8 */
#define GPIO_GRAY_SENSOR_CH7_PORT                                        (GPIOA)
#define GPIO_GRAY_SENSOR_CH7_PIN                                (DL_GPIO_PIN_15)
#define GPIO_GRAY_SENSOR_CH7_IOMUX                               (IOMUX_PINCM37)
/* Defines for CH8: GPIOB.18 with pinCMx 44 on package pin 15 */
#define GPIO_GRAY_SENSOR_CH8_PORT                                        (GPIOB)
#define GPIO_GRAY_SENSOR_CH8_PIN                                (DL_GPIO_PIN_18)
#define GPIO_GRAY_SENSOR_CH8_IOMUX                               (IOMUX_PINCM44)
/* Port definition for Pin Group GPIO_BTN1 */
#define GPIO_BTN1_PORT                                                   (GPIOA)

/* Defines for PIN_BTN1: GPIOA.18 with pinCMx 40 on package pin 11 */
#define GPIO_BTN1_PIN_BTN1_PIN                                  (DL_GPIO_PIN_18)
#define GPIO_BTN1_PIN_BTN1_IOMUX                                 (IOMUX_PINCM40)
/* Port definition for Pin Group GPIO_BTN2 */
#define GPIO_BTN2_PORT                                                   (GPIOB)

/* Defines for PIN_BTN2: GPIOB.14 with pinCMx 31 on package pin 2 */
#define GPIO_BTN2_PIN_BTN2_PIN                                  (DL_GPIO_PIN_14)
#define GPIO_BTN2_PIN_BTN2_IOMUX                                 (IOMUX_PINCM31)


/* clang-format on */

void SYSCFG_DL_init(void);
void SYSCFG_DL_initPower(void);
void SYSCFG_DL_GPIO_init(void);
void SYSCFG_DL_SYSCTL_init(void);

bool SYSCFG_DL_SYSCTL_SYSPLL_init(void);
void SYSCFG_DL_PWM_TB6612_init(void);
void SYSCFG_DL_QEI_ENCODER_LEFT_init(void);
void SYSCFG_DL_TIMER_0_init(void);
void SYSCFG_DL_UART_0_init(void);
void SYSCFG_DL_UART_2_init(void);


bool SYSCFG_DL_saveConfiguration(void);
bool SYSCFG_DL_restoreConfiguration(void);

#ifdef __cplusplus
}
#endif

#endif /* ti_msp_dl_config_h */
