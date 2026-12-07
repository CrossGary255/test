/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    main.c
  * @brief   Assignment3 Task2
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "usart.h"
#include "gpio.h"

#include <stdio.h>
#include <string.h>

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);

/* USER CODE BEGIN PV */
uint8_t rx_byte=0;
char line[2][40];
uint8_t which=0;
uint8_t idx=0;
char tx[48];
/* USER CODE END PV */

/* USER CODE BEGIN 0 */
void solve(void)
{
  int len1=(int)strlen(line[0]);
  int len2=(int)strlen(line[1]);
  int best=0;
  int bp=0;
  int i=0;
  int j=0;
  int k=0;

  for(i=0;i<len1;i++)
  {
    for(j=0;j<len2;j++)
    {
      k=0;

      while(line[0][i+k]&&line[1][j+k]&&line[0][i+k]==line[1][j+k])
      {
        k++;
      }

      if(k>best)
      {
        best=k;
        bp=i;
      }
    }
  }

  if(best==0)
  {
    sprintf(tx,"NONE\r\n");
  }
  else
  {
    memcpy(tx,line[0]+bp,(size_t)best);
    tx[best]='\r';
    tx[best+1]='\n';
    tx[best+2]='\0';
  }

  HAL_UART_Transmit(&huart1,(uint8_t*)tx,(uint16_t)strlen(tx),100);
}

void parse(uint8_t b)
{
  if(b=='\r')
  {
    return;
  }

  if(b=='\n')
  {
    line[which][idx]='\0';
    idx=0;

    if(which==0)
    {
      which=1;
    }
    else
    {
      solve();
      which=0;
    }
  }
  else
  {
    if(idx<32)
    {
      line[which][idx]=(char)b;
      idx++;
    }
  }
}
/* USER CODE END 0 */

int main(void)
{
  HAL_Init();

  SystemClock_Config();

  MX_GPIO_Init();
  MX_USART1_UART_Init();

  /* USER CODE BEGIN 2 */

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