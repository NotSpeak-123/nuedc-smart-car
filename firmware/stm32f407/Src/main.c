/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : 滚球平衡PID控制 + 步进电机序列
  ******************************************************************************
  */
/* USER CODE END Header */

#include "main.h"
#include "dma.h"
#include "usart.h"
#include "gpio.h"

/* USER CODE BEGIN Includes */
#include "Emm_V5.h"
#include "math.h"
/* USER CODE END Includes */

/* USER CODE BEGIN PTD */
/* USER CODE END PTD */

/* USER CODE BEGIN PD */
#define  LONG_PRESS_CNT    50    /* 50×10ms = 500ms 长按触发阈值 */

/* ====== PID 可调参数 ====== */
#define  PID_PERIOD_MS     40    /* 控制周期(ms)                          */
#define  KP_POS            8.8f  /* 比例系数(正坐标)                      */
#define  KP_NEG           16.0f  /* 比例系数(负坐标)：球偏左时更大推力     */
#define  KI                0.3f /* 积分系数：消除稳态误差                  */
#define  KD                2.5f  /* 微分系数：刹车阻尼 (球冲回0时反向制动)  */
#define  KA                0.5f  /* 加速度系数：预见性补偿              */
#define  DEADBAND_MM       3     /* 死区(mm)：|偏差|<此值→停止，防丝杆抖动  */
#define  MAX_SPEED_RPM     1500  /* 最高转速(RPM)                         */
#define  MIN_SPEED_RPM     200    /* 最低转速(RPM)，太低丝杆推不动           */
#define  ACC               0     /* 加速度(0=立即响应，平衡需要快速反应)     */
/* USER CODE END PD */

/* USER CODE BEGIN PM */
/* USER CODE END PM */

/* USER CODE BEGIN PV */
/* USER CODE END PV */

void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
void Run_Motor_Sequence(void);
void PID_Balance_Init(void);
void PID_Balance_Step(int16_t error_mm);
/* USER CODE END PFP */

/* USER CODE BEGIN 0 */
/* USER CODE END 0 */

int main(void)
{
  /* USER CODE BEGIN 1 */
  /* USER CODE END 1 */

  HAL_Init();
  /* USER CODE BEGIN Init */
  /* USER CODE END Init */

  SystemClock_Config();
  /* USER CODE BEGIN SysInit */
  /* USER CODE END SysInit */

  MX_GPIO_Init();
  MX_DMA_Init();
  MX_USART3_UART_Init();   /* 步进电机驱动器  */
  MX_USART2_UART_Init();   /* 视觉模块        */
  /* USER CODE BEGIN 2 */

  /* PB2 LED */
  {
    GPIO_InitTypeDef g = {0};
    __HAL_RCC_GPIOB_CLK_ENABLE();
    g.Pin = GPIO_PIN_2;
    g.Mode = GPIO_MODE_OUTPUT_PP;
    g.Pull = GPIO_NOPULL;
    g.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOB, &g);
  }

  /* PA0 按键 (SW1/WKUP, 外部下拉, 按下=高电平) */
  {
    GPIO_InitTypeDef g = {0};
    g.Pin = GPIO_PIN_0;
    g.Mode = GPIO_MODE_INPUT;
    g.Pull = GPIO_PULLDOWN;
    HAL_GPIO_Init(GPIOA, &g);
  }

  /* 电机串口：开启 DMA 接收 + IDLE 中断 */
  __HAL_UART_CLEAR_IDLEFLAG(&huart3);
  __HAL_UART_ENABLE_IT(&huart3, UART_IT_IDLE);
  HAL_UART_Receive_DMA(&huart3, (uint8_t *)rxCmd, CMD_LEN);

  HAL_Delay(800); /* 等待驱动器启动 */

  Emm_V5_En_Control(1, true, false);  /* 使能电机 */
  HAL_Delay(100);

  /* === 上电自动进入平衡模式 === */
  PID_Balance_Init();
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, GPIO_PIN_SET); /* LED 亮 = 运行中 */

  /* USER CODE BEGIN WHILE */
  /* USER CODE END 2 */

  while (1)
  {
    /* USER CODE END WHILE */
    /* USER CODE BEGIN 3 */

    /* ---- 按键长按检测 ---- */
    static uint32_t btn_cnt = 0;
    static bool     bal_mode = true;  /* true=平衡模式, false=空闲 */

    if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_SET)
      btn_cnt++;
    else
      btn_cnt = 0;

    /* 长按：平衡→执行序列后退出, 空闲→回到平衡 */
    if (btn_cnt >= LONG_PRESS_CNT)
    {
      HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, GPIO_PIN_RESET);

      if (bal_mode)
      {
        bal_mode = false;              /* 先退出平衡，防止PID继续发指令 */
        Emm_V5_Stop_Now(1, false);
        HAL_Delay(100);
        Run_Motor_Sequence();          /* 执行序列 */
        HAL_Delay(100);
        Emm_V5_Stop_Now(1, false);     /* 序列后确保停止 */
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, GPIO_PIN_RESET); /* LED 灭 */
      }
      else
      {
        PID_Balance_Init();            /* 回到平衡 */
        bal_mode = true;
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, GPIO_PIN_SET);   /* LED 亮 */
      }

      while (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_SET);
      HAL_Delay(50);
      btn_cnt = 0;
    }

    /* ---- 平衡模式：收到视觉误差 → 滤波 → PID 计算 → 控制电机 ---- */
    if (bal_mode && vision_ready)
    {
      static float filt_val = 0;
      static bool  filt_init = false;
      vision_ready = false;

      if (!filt_init) { filt_val = (float)(ball_error_mm  ); filt_init = true; }
      else { filt_val = 0.3f * (float)(ball_error_mm ) + 0.7f * filt_val; }

      PID_Balance_Step((int16_t)filt_val);
    }

    HAL_Delay(PID_PERIOD_MS); /* 40ms 控制周期 */
  }
  /* USER CODE END 3 */
}

void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 168;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    Error_Handler();

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
    Error_Handler();
}

/* USER CODE BEGIN 4 */

/* ================================================================
 *  PID 平衡控制器 — 位置模式，每周期限幅
 * ================================================================ */

#define  POS_LIMIT    6400    /* 每周期脉冲上限 */
#define  POS_GAIN     1.3f    /* 脉冲幅度倍乘 */
#define  CW_BOOST      1.3f   /* CW方向脉冲倍乘 */
#define  NEAR_ZONE_MM   4       /* 近零区范围(mm) */
#define  NEAR_GAIN     9.5f   /* 近零区 KP倍乘: KP×5=6.5 */
#define  NEAR_MIN_DP   100     /* 近零区最小脉冲, 保证一定动 */

/* 前馈加速补偿: 球突然加速时临时增大 KP */
#define  FF_SPEED_THR   40     /* 球速阈值(mm/s), 超过触发前馈  */
#define  FF_KP_BOOST    2.0f   /* KP 倍乘, 越大反应越猛          */
#define  FF_HOLD_CYCLES 5     /* 前馈持续周期数(15×40ms=600ms)  */

static float   pid_i       = 0.0f;
static int16_t pid_last    = 0;
static float   last_v      = 0.0f;
static bool    pid_ok      = false;
static int32_t balance_pos = 0;
static int32_t ff_timer    = 0;     /* 前馈剩余周期 */

void PID_Balance_Init(void)
{
  pid_i       = 0.0f;
  pid_last    = 0;
  last_v      = 0.0f;
  balance_pos = 0;
  ff_timer    = 0;
  pid_ok      = true;
}

void PID_Balance_Step(int16_t err)
{
  if (!pid_ok) return;

  if      (err < -3) err -= 8;  /* 负坐标偏移 */
  else if (err >  3) err += 5;  /* 正坐标偏移 */

  /* 1. 积分项 I */
  pid_i += (float)err * (float)PID_PERIOD_MS * 0.001f;
  if      (pid_i >  80.0f) pid_i =  80.0f;
  else if (pid_i < -80.0f) pid_i = -80.0f;

  /* 2. 球速 V = 偏差变化率 (mm/s) */
  float v = (float)(err - pid_last) * 1000.0f / (float)PID_PERIOD_MS;
  pid_last = err;
  if (v > -8.0f && v < 8.0f) v = 0.0f;

  /* 2b. 前馈: 球速超阈值且不在前馈中 → 触发一次 KP 增强 */
  if (ff_timer == 0 && (v > FF_SPEED_THR || v < -FF_SPEED_THR))
    ff_timer = FF_HOLD_CYCLES;  /* 仅当计时器归零才允许重新触发 */
  float ff_boost = (ff_timer > 0) ? FF_KP_BOOST : 1.0f;
  if (ff_timer > 0) ff_timer--;

  /* 3. 球加速度 A = 速度变化率 (mm/s^2) */
  float a = (v - last_v) * 1000.0f / (float)PID_PERIOD_MS;
  last_v = v;
  if (a > -50.0f && a < 50.0f) a = 0.0f;

  /* 4. PID+加速度 输出，近零区分段增益 */
  float kp_base = (err < 0) ? KP_NEG : KP_POS;
  float kp_eff  = (err <= NEAR_ZONE_MM && err >= -NEAR_ZONE_MM) ? kp_base * NEAR_GAIN : kp_base;
  kp_eff *= ff_boost;  /* 前馈加速补偿 */
  float kd_eff = (err <= NEAR_ZONE_MM && err >= -NEAR_ZONE_MM) ? 0.0f : KD;
  float out = kp_eff * (float)err + KI * pid_i + kd_eff * v + KA * a;

  /* 5. 死区 */
  if (err <= DEADBAND_MM && err >= -DEADBAND_MM) return;

  /* 6. 输出 -> 脉冲增量 */
  int32_t dp = (int32_t)(out * POS_GAIN * 3200.0f * (float)PID_PERIOD_MS / 60000.0f);
  if (dp >  POS_LIMIT) dp =  POS_LIMIT;
  if (dp < -POS_LIMIT) dp = -POS_LIMIT;

  /* 7. 误差穿零 -> 清零累计位置 */
  if ((err > 0 && pid_last < 0) || (err < 0 && pid_last > 0))
    balance_pos = 0;

  /* 8. 近零区最小步长 */
  int32_t min_dp = (err <= NEAR_ZONE_MM && err >= -NEAR_ZONE_MM) ? NEAR_MIN_DP : 5;
  if (dp > -min_dp && dp < min_dp)
  {
    if (dp > 0) dp =  min_dp;
    else if (dp < 0) dp = -min_dp;
  }

  balance_pos += dp;

  /* 9. 速度 = |out|, 限幅 */
  int speed = (int)fabsf(out);
  if (speed > MAX_SPEED_RPM) speed = MAX_SPEED_RPM;
  if (speed < MIN_SPEED_RPM) speed = MIN_SPEED_RPM;

  /* 10. 发相对位置指令 (CW * CW_BOOST) */
  if (dp > 0)
    Emm_V5_Pos_Control(1, 1, (uint16_t)speed, ACC, (uint32_t)dp, 1, false);  /* CCW */
  else
  {
    uint32_t cw_pulses = (uint32_t)((float)(-dp) * CW_BOOST);
    Emm_V5_Pos_Control(1, 0, (uint16_t)speed, ACC, cw_pulses, 1, false);  /* CW  */
  }
}

/* ================================================================
 *  电机序列 (长按触发, 位置模式)
 * ================================================================ */

static uint32_t MoveWait(uint32_t pulses, uint16_t rpm)
{
  return (uint32_t)((float)pulses * 60000.0f / 3200.0f / (float)rpm) + 1000;
}

void Run_Motor_Sequence(void)
{
  uint32_t w;
  /* Step 1 */
  w = MoveWait(1800, 3000);
  Emm_V5_Pos_Control(1, 0, 100, 1, 1600, 1, false);
  HAL_Delay(w);

  w = MoveWait(1400, 1000);
  Emm_V5_Pos_Control(1, 1, 1500, 40, 400, 1, false);
  HAL_Delay(w);

  /* Step 2 */
  w = MoveWait(1400, 1000);
  Emm_V5_Pos_Control(1, 1, 3000, 250, 1600, 1, false);
  HAL_Delay(w);

  /* Step 3 */
  w = MoveWait(1067, 800);
  Emm_V5_Pos_Control(1, 0, 100, 1, 50, 1, false);
  HAL_Delay(w);
}

/* USER CODE END 4 */

void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  while(1);
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
