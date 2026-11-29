/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    main.c
  * @brief   Assignment2 Task2
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "tim.h"
#include "gpio.h"

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);

/* USER CODE BEGIN PV */
volatile uint32_t g_ms=0;
/* USER CODE END PV */

int main(void)
{
  /* USER CODE BEGIN 1 */
  uint32_t last=0;

  uint16_t led_ccr=0;
  int8_t led_dir=1;

  uint16_t srv_ccr=500;
  int8_t srv_dir=1;
  /* USER CODE END 1 */

  HAL_Init();

  SystemClock_Config();

  MX_GPIO_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();

  /* USER CODE BEGIN 2 */
  HAL_TIM_Base_Start_IT(&htim2);

  HAL_TIM_PWM_Start(&htim3,TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim4,TIM_CHANNEL_1);
  /* USER CODE END 2 */

  while(1)
  {
    /* USER CODE BEGIN 3 */

    if(g_ms-last>=20)
    {
      last+=20;

      if(led_dir==1)
      {
        led_ccr+=20;

        if(led_ccr>=1000)
        {
          led_ccr=1000;
          led_dir=-1;
        }
      }
      else
      {
        led_ccr-=20;

        if(led_ccr<=0)
        {
          led_ccr=0;
          led_dir=1;
        }
      }

      __HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_1,led_ccr);

      if(srv_dir==1)
      {
        srv_ccr+=20;

        if(srv_ccr>=2500)
        {
          srv_ccr=2500;
          srv_dir=-1;
        }
      }
      else
      {
        srv_ccr-=20;

        if(srv_ccr<=500)
        {
          srv_ccr=500;
          srv_dir=1;
        }
      }

      __HAL_TIM_SET_COMPARE(&htim4,TIM_CHANNEL_1,srv_ccr);
    }

    /* USER CODE END 3 */
  }
}

/**
  * @brief System Clock Configuration
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct={0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct={0};

  RCC_OscInitStruct.OscillatorType=RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState=RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue=RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState=RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState=RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource=RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL=RCC_PLL_MUL9;

  if(HAL_RCC_OscConfig(&RCC_OscInitStruct)!=HAL_OK)
  {
    Error_Handler();
  }

  RCC_ClkInitStruct.ClockType=RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                            |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource=RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider=RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider=RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider=RCC_HCLK_DIV1;

  if(HAL_RCC_ClockConfig(&RCC_ClkInitStruct,FLASH_LATENCY_2)!=HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if(htim->Instance==TIM2)
  {
    g_ms++;
  }
}
/* USER CODE END 4 */

/**
  * @brief  Error handler
  */
void Error_Handler(void)
{
  __disable_irq();

  while(1)
  {
  }
}