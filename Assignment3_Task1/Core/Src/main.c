/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    main.c
  * @brief   Assignment3 Task1 UART
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include "CRCs.h"

#include <stdio.h>
#include <string.h>

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);

/* USER CODE BEGIN PV */
uint8_t rx_byte=0;
uint8_t step=0;
uint8_t frame[3];
char tx[32];
/* USER CODE END PV */

/* USER CODE BEGIN 0 */
void servo_set(uint8_t a)
{
  uint16_t ccr=0;

  if(a>180)
  {
    a=180;
  }

  ccr=(uint16_t)(500+(uint16_t)a*2000/180);

  __HAL_TIM_SET_COMPARE(&htim4,TIM_CHANNEL_1,ccr);
}

void parse(uint8_t b)
{
  if(step==0)
  {
    if(b==0xA5)
    {
      frame[0]=b;
      step=1;
    }
  }
  else if(step==1)
  {
    frame[1]=b;
    step=2;
  }
  else
  {
    frame[2]=b;
    step=0;

    if(CRC08_Verify(frame,3)==1)
    {
      if(frame[1]<=180)
      {
        servo_set(frame[1]);

        sprintf(tx,"ANGLE %d\r\n",frame[1]);

        HAL_UART_Transmit(&huart1,(uint8_t*)tx,(uint16_t)strlen(tx),100);
      }
    }
  }
}
/* USER CODE END 0 */

int main(void)
{
  HAL_Init();

  SystemClock_Config();

  MX_GPIO_Init();
  MX_TIM4_Init();
  MX_USART1_UART_Init();

  /* USER CODE BEGIN 2 */
  HAL_TIM_PWM_Start(&htim4,TIM_CHANNEL_1);
  /* USER CODE END 2 */

  while(1)
  {
    /* USER CODE BEGIN 3 */

    if(HAL_UART_Receive(&huart1,&rx_byte,1,100)==HAL_OK)
    {
      parse(rx_byte);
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