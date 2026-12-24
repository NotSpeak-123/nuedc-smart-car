/**
  ******************************************************************************
  * File Name          : USART.h
  * Description        : This file provides code for the configuration
  *                      of the USART instances.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __usart_H
#define __usart_H
#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

#include "stdbool.h"

/* USER CODE END Includes */

extern UART_HandleTypeDef huart3;
extern DMA_HandleTypeDef hdma_usart3_rx;
extern DMA_HandleTypeDef hdma_usart3_tx;

extern UART_HandleTypeDef huart2;               /* USART2: vision RX */

/* USER CODE BEGIN Private defines */

#define  CMD_LEN         255
#define  VISION_BUF_LEN  32

extern __IO bool     rxFrameFlag;
extern __IO uint8_t  rxCmd[CMD_LEN];
extern __IO uint8_t  rxCount;

extern __IO uint8_t  vision_rx_buf[VISION_BUF_LEN]; /* vision rx buffer */
extern __IO uint8_t  vision_idx;                     /* vision rx index */
extern __IO bool     vision_ready;                   /* vision frame ready */
extern __IO int16_t  ball_error_mm;                  /* ball error from center (mm) */

/* USER CODE END Private defines */

void MX_USART3_UART_Init(void);
void MX_USART2_UART_Init(void);                     /* vision UART init */
void Vision_Parse(void);                            /* vision data parser */

/* USER CODE BEGIN Prototypes */

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif
#endif /*__ usart_H */

/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
