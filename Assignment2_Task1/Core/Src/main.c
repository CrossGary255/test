/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    main.c
  * @brief   Assignment2 Task1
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
volatile uint32_t edge_ms=0;
volatile uint8_t lsr=0;
/* USER CODE END PV */

int main(void)
{
  /* USER CODE BEGIN 1 */
  uint8_t pressing=0;
  uint32_t press_ms=0;
  uint32_t release_ms=0;
  uint8_t long_flag=0;

  uint8_t fast_mode=0;
  uint32_t fast_last=0;
  uint8_t led_on=0;
  /* USER CODE END 1 */

  HAL_Init();

  SystemClock_Config();

  MX_GPIO_Init();
  MX_TIM2_Init();

  /* USER CODE BEGIN 2 */
  HAL_TIM_Base_Start_IT(&htim2);
  /* USER CODE END 2 */

  while(1)
  {
    /* USER CODE BEGIN 3 */

    if(fast_mode==1)
    {
      if(g_ms-fast_last>=100)
      {
        fast_last+=100;
        HAL_GPIO_TogglePin(LED_GPIO_Port,LED_Pin);
      }
    }

    if(lsr==1)
    {
      if(HAL_GPIO_ReadPin(KEY_GPIO_Port,KEY_Pin)==GPIO_PIN_RESET)
      {
        if(g_ms-edge_ms>=20)
        {
          lsr=0;

          if(pressing==0)
          {
            if(g_ms-release_ms>=50)
            {
              pressing=1;
              press_ms=g_ms;
              long_flag=0;
            }
          }
        }
      }
      else
      {
        lsr=0;
      }
    }

    if(pressing==1)
    {
      if(g_ms-press_ms>=1000)
      {
        long_flag=1;
      }
    }

    if(pressing==1)
    {
      if(HAL_GPIO_ReadPin(KEY_GPIO_Port,KEY_Pin)==GPIO_PIN_SET)
      {
        pressing=0;
        release_ms=g_ms;

        if(long_flag==1)
        {
          fast_mode=!fast_mode;

          if(fast_mode==1)
          {
            fast_last=g_ms;
          }
          else
          {
            HAL_GPIO_WritePin(LED_GPIO_Port,LED_Pin,led_on?GPIO_PIN_SET:GPIO_PIN_RESET);
          }
        }
        else
        {
          led_on=!led_on;

          if(fast_mode==0)
          {
            HAL_GPIO_WritePin(LED_GPIO_Port,LED_Pin,led_on?GPIO_PIN_SET:GPIO_PIN_RESET);
          }
        }
      }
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
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  if(GPIO_Pin==KEY_Pin)
  {
    edge_ms=g_ms;
    lsr=1;
  }
}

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