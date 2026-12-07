/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    main.c
  * @brief   Assignment3 Task1 USB
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/

#include "main.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include "usb_device.h"
#include "usbd_cdc_if.h"
#include "CRCs.h"

#include <stdio.h>
#include <string.h>

extern USBD_HandleTypeDef hUsbDeviceFS;

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);

/* USER CODE BEGIN PV */
uint8_t rx_byte=0;
uint8_t step=0;
uint8_t frame[3];
char tx[32];

volatile uint8_t fifo[64];
volatile uint8_t fifo_w=0;
volatile uint8_t fifo_r=0;
/* USER CODE END PV */

/* USER CODE BEGIN 0 */
void fifo_put(uint8_t b)
{
  uint8_t n=(uint8_t)((fifo_w+1)&0x3F);

  if(n!=fifo_r)
  {
    fifo[fifo_w]=b;
    fifo_w=n;
  }
}

uint8_t fifo_get(uint8_t *b)
{
  if(fifo_r==fifo_w)
  {
    return 0;
  }

  *b=fifo[fifo_r];
  fifo_r=(uint8_t)((fifo_r+1)&0x3F);
  return 1;
}

void reply(char *s)
{
  uint32_t to=0;

  HAL_UART_Transmit(&huart1,(uint8_t*)s,(uint16_t)strlen(s),100);

  if(hUsbDeviceFS.dev_state==USBD_STATE_CONFIGURED)
  {
    while(CDC_Transmit_FS((uint8_t*)s,(uint16_t)strlen(s))==USBD_BUSY)
    {
      HAL_Delay(1);

      to++;

      if(to>20)
      {
        break;
      }
    }
  }
}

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

        reply(tx);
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
  MX_USB_DEVICE_Init();

  /* USER CODE BEGIN 2 */
  HAL_TIM_PWM_Start(&htim4,TIM_CHANNEL_1);
  /* USER CODE END 2 */

  while(1)
  {
    /* USER CODE BEGIN 3 */

    if(HAL_UART_Receive(&huart1,&rx_byte,1,1)==HAL_OK)
    {
      fifo_put(rx_byte);
    }

    while(fifo_get(&rx_byte)==1)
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