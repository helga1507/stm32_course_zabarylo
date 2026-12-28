/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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
#include "stdbool.h"

#define SEG_A_0		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_10, 0)
#define SEG_A_1		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_10, 1)
#define SEG_B_0		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_3, 0)
#define SEG_B_1		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_3, 1)
#define SEG_C_0		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, 0)
#define SEG_C_1		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, 1)
#define SEG_D_0		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, 0)
#define SEG_D_1		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, 1)
#define SEG_E_0		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10, 0)
#define SEG_E_1		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10, 1)
#define SEG_F_0		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, 0)
#define SEG_F_1		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, 1)
#define SEG_G_0		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_9, 0)
#define SEG_G_1		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_9, 1)
#define SEG_DP_0	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, 0)
#define SEG_DP_1	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, 1)

 int num = 0;

bool old_button_state = true;
bool new_button_state = true;


/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void show_number(int num);
bool debounce (bool old);


// Where it comes from?
// EXTI1_IRQHandler -> click right HAL_GPIO_EXTI_IRQHandler -> open declaration -> copy callback.
// Why?
// To keep all code in the same file (main) instead of searching changes in other files.
// Original function in HAL_GPIO_EXTI_IRQHandler has "__weak":
// it means, that if there are functions with the same names - the one without __weak will be run
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{

	if (GPIO_Pin == GPIO_PIN_0) {
		// static by default = 0
		// Static variable saves the value for another call and it keeps in the memory
		// (regular variable is removed from the memory after finishing the function, static - no).
		// Static variable initialized only once during compilation.
		static unsigned long time_del;

		if (HAL_GetTick() - time_del > 150) {
			static uint8_t numb = 0;

			numb = numb > 8  ? 0 : numb + 1 ;
			show_number(numb);

			time_del = HAL_GetTick();
		}
	}
	// This callback works for all interruptions, so we need to identify which port gave a signal
//	if (GPIO_Pin == GPIO_PIN_0) {
//		show_number(0);
//		for (uint32_t i = 0; i <= 5000000; i++);
//	}

	if (GPIO_Pin == GPIO_PIN_1) {
		show_number(1);
		for (uint32_t i = 0; i <= 5000000; i++);
	}

	if (GPIO_Pin == GPIO_PIN_4) {
		show_number(4);
		for (uint32_t i = 0; i <= 5000000; i++);
	}


	// Delay library in interruption handler doesn't work in STM32
	//	HAL_Delay(3000);

		// use empty cycle to make a delay
//		for (uint32_t i = 0; i <= 5000000; i++);
}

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
  /* USER CODE BEGIN 2 */
  show_number(num);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {

//  	new_button_state = debounce(old_button_state);
//
//  	if (new_button_state == false && old_button_state == true) {
//			num = num > 8  ? 0 : num + 1 ;
//			show_number(num);
//		}
//
//  	old_button_state = new_button_state;

//  	const bool isButtonOn = !HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_0);
//
//  	while(isButtonOn) {
//
//  	}

//   	for (uint8_t i = 0; i <= 9; i++) {
//  		show_number(i);
//  		HAL_Delay(1200);
//  	}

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

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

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
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10|GPIO_PIN_3|GPIO_PIN_4|GPIO_PIN_5, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10, GPIO_PIN_RESET);

  /*Configure GPIO pin : PC0 */
  GPIO_InitStruct.Pin = GPIO_PIN_0;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pin : PC1 */
  GPIO_InitStruct.Pin = GPIO_PIN_1;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pin : PA4 */
  GPIO_InitStruct.Pin = GPIO_PIN_4;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : PB0 */
  GPIO_InitStruct.Pin = GPIO_PIN_0;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : PB10 PB3 PB4 PB5 */
  GPIO_InitStruct.Pin = GPIO_PIN_10|GPIO_PIN_3|GPIO_PIN_4|GPIO_PIN_5;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : PC7 */
  GPIO_InitStruct.Pin = GPIO_PIN_7;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : PA8 PA9 PA10 */
  GPIO_InitStruct.Pin = GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI0_IRQn, 3, 0);
  HAL_NVIC_EnableIRQ(EXTI0_IRQn);

  HAL_NVIC_SetPriority(EXTI1_IRQn, 4, 0);
  HAL_NVIC_EnableIRQ(EXTI1_IRQn);

  HAL_NVIC_SetPriority(EXTI4_IRQn, 5, 0);
  HAL_NVIC_EnableIRQ(EXTI4_IRQn);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
bool debounce (bool old) {
	bool new = HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_0);

	if (new != old) {
		HAL_Delay(6);

		new = HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_0);
	}

	return new;
}

void show_number(int num) {
	switch (num) {
		case 0:
			SEG_A_1;SEG_B_1;SEG_C_1;SEG_D_1;SEG_E_1;SEG_F_1;SEG_G_0;SEG_DP_0;
			break;
		case 1:
			SEG_A_0;SEG_B_1;SEG_C_1;SEG_D_0;SEG_E_0;SEG_F_0;SEG_G_0;SEG_DP_0;
			break;
		case 2:
			SEG_A_1;SEG_B_1;SEG_C_0;SEG_D_1;SEG_E_1;SEG_F_0;SEG_G_1;SEG_DP_0;
			break;
		case 3:
			SEG_A_1;SEG_B_1;SEG_C_1;SEG_D_1;SEG_E_0;SEG_F_0;SEG_G_1;SEG_DP_0;
			break;
		case 4:
			SEG_A_0;SEG_B_1;SEG_C_1;SEG_D_0;SEG_E_0;SEG_F_1;SEG_G_1;SEG_DP_0;
			break;
		case 5:
			SEG_A_1;SEG_B_0;SEG_C_1;SEG_D_1;SEG_E_0;SEG_F_1;SEG_G_1;SEG_DP_0;
			break;
		case 6:
			SEG_A_1;SEG_B_0;SEG_C_1;SEG_D_1;SEG_E_1;SEG_F_1;SEG_G_1;SEG_DP_1;
			break;
		case 7:
			SEG_A_1;SEG_B_1;SEG_C_1;SEG_D_0;SEG_E_0;SEG_F_0;SEG_G_0;SEG_DP_0;
			break;
		case 8:
			SEG_A_1;SEG_B_1;SEG_C_1;SEG_D_1;SEG_E_1;SEG_F_1;SEG_G_1;SEG_DP_0;
			break;
		case 9:
			SEG_A_1;SEG_B_1;SEG_C_1;SEG_D_1;SEG_E_0;SEG_F_1;SEG_G_1;SEG_DP_1;
			break;
		default:
			SEG_A_1;SEG_B_1;SEG_C_0;SEG_D_0;SEG_E_0;SEG_F_1;SEG_G_1;SEG_DP_0;
	}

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
#ifdef USE_FULL_ASSERT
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
