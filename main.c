/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include "ssd1306_oled.h"
#include "TMP102xxDRL.h"
#include <string.h>
#include <stdio.h>

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

#define MAX_TEMP 150
#define MIN_TEMP 10


void i2c_scan();
//
//!!!!!!!!!!!

//!!!!!!!!!!!

//!!!!!!!!!!!

//short ad0 to ground for address 48

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;

UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);
static void MX_USART1_UART_Init(void);
/* USER CODE BEGIN PFP */

void turn_heater_on();
void turn_heater_off();
int butt_pressed();

void heater_pid(int set_temp,int curr_temp);

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C1_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

  //przyciski naciskane pojedynczo -up down
  //dwa na raz - zatwierdz, wybierz opcje z menu

  int set_temp=150;
  int curr_temp=0,old_temp=0;

  char buf[MAX_CH_IN_LINE]={0};
  sprintf(buf,"PRESS BUT");


  while(OLED_init()!=HAL_OK){
	  char MSG[100]={0};
	  sprintf(MSG,"cant init oled\r\n");
	  HAL_UART_Transmit(&huart1, MSG, sizeof(MSG), 1000);
	  HAL_Delay(500);
  }
  OLED_reset_RAM();
  OLED_print(buf,0,0);

//  while(butt_pressed()==0){
//	 HAL_Delay(200);
//  }

  init_temp();
  turn_heater_off();
   while (1)
   {
	  int ret=is_termom();
	  OLED_reset_RAM();
	  OLED_print("SET:",strlen("SET:"),0);
	  OLED_print("CURR:",strlen("CURR:"),1);
	  //HAL_UART_Transmit(&huart1, MSG, sizeof(MSG), 1000);

	  while(ret==HAL_OK){

		 if(1==1){
		//	  set_temp+=1;
			  if(set_temp>MAX_TEMP)set_temp=MIN_TEMP;

		  	  char temp_ch[MAX_CH_IN_LINE]={0};
			  sprintf(temp_ch,"%d *C",set_temp);
			  OLED_print(temp_ch,strlen("SET:")*FONT_SIZE*2,0);
		  }

		  if(curr_temp!=old_temp){
			  char temp_ch[MAX_CH_IN_LINE]={0};
			  sprintf(temp_ch,"%d *C",curr_temp);
			  OLED_print(temp_ch,strlen("CURR:")*FONT_SIZE*2,1);
		  }

		  old_temp=curr_temp;
	  	  curr_temp=(int)get_temp();
	  	  ret=is_termom();
	  	  HAL_Delay(300);
		  heater_pid(set_temp,curr_temp);

		  char MSG[100]={0};

		  if(is_termom()==HAL_OK){
			  sprintf(MSG,"temp=%d set temp=%d\r\n",curr_temp,set_temp);
			  HAL_UART_Transmit(&huart1, MSG, sizeof(MSG), 1000);
		  }
		  else{
			  sprintf(MSG,"error r\n");
			  HAL_UART_Transmit(&huart1, MSG, sizeof(MSG), 1000);
		  }
	  }

	  turn_heater_off();
	  OLED_reset_RAM();
	  char buf5[MAX_CH_IN_LINE]={0};
	  sprintf(buf5,"ERROR=%d",ret);
	  OLED_print(buf5,0,0);
	  HAL_Delay(500);

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 100000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */
  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(HEATER_ON_GPIO_Port, HEATER_ON_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : HEATER_ON_Pin */
  GPIO_InitStruct.Pin = HEATER_ON_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(HEATER_ON_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : BUTT_Pin */
  GPIO_InitStruct.Pin = BUTT_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(BUTT_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */
  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

int butt_pressed(){
	if(HAL_GPIO_ReadPin(BUTT_GPIO_Port, BUTT_Pin)==1){
		HAL_Delay(50);
		if(HAL_GPIO_ReadPin(BUTT_GPIO_Port, BUTT_Pin)==1)return 1;
	}
	return 0;
}

void heater_pid(int set_temp,int curr_temp){
//	int error=set_temp-curr_temp;//100-50
//	integ_error+=error;//50
//	int out=error*P+integ_error*I;
//	if(out>0 && curr_temp<MAX_TEMP){
//		turn_heater_on();
//	}
//	else{
//		turn_heater_off();
//	}
	if(set_temp-curr_temp>0 && curr_temp<MAX_TEMP){
		turn_heater_on();
	}
	else{
		turn_heater_off();
	}
}

void turn_heater_on(){
	HAL_GPIO_WritePin(HEATER_ON_GPIO_Port, HEATER_ON_Pin, GPIO_PIN_SET);
}

void turn_heater_off(){
	HAL_GPIO_WritePin(HEATER_ON_GPIO_Port, HEATER_ON_Pin, GPIO_PIN_RESET);
}


void i2c_scan(){
	uint8_t buf[2]={0};
	buf[0]=0;
	HAL_UART_Transmit(&huart1, "start\r\n",strlen("start\r\n")* sizeof(char), 1000);

	for(int i=0;i<255;i++){
		int ret=HAL_I2C_Master_Transmit(&hi2c1,i,buf,1,1<<25);
		char MSG[100]={0};

		switch(ret){
			case  HAL_OK:{
				sprintf(MSG, "address=%d is OK\r\n", i);
				break;
			}
			case  HAL_ERROR:{
			//	sprintf(MSG, "address=%d ERROR\r\n", i);
				break;
			}
			case  HAL_BUSY:{
				sprintf(MSG, "address=%d is BUSY\r\n", i);
				break;
			}
			case  HAL_TIMEOUT:{
				sprintf(MSG, "address=%d TIMEOUT\r\n", i);
				break;
			}
			default:
				break;
		}

		HAL_UART_Transmit(&huart1, MSG, sizeof(MSG), 1000);
	}
	HAL_UART_Transmit(&huart1, "\r\n", strlen("\r\n"), 1000);


}

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
