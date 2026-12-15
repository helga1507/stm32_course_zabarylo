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
#define ARRAY_LEN(a)  (sizeof(a) / sizeof((a)[0]))

typedef struct {
	GPIO_TypeDef* port;
	uint16_t pins;
} PortPins_t;

typedef struct {
	const PortPins_t *portPin;
	int size;
} ListPorts_t;

void show_number(const PortPins_t *listPP, size_t sizeList);
void show_number_switch(int num);
bool debounce (bool old);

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
  show_number_switch(num);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {

  	/* use show_number
  	// all - whithout g
  	const PortPins_t noll[] = {
  			{ GPIOB, GPIO_PIN_10|GPIO_PIN_3|GPIO_PIN_4|GPIO_PIN_5 },
				{ GPIOA, GPIO_PIN_8|GPIO_PIN_10}
  	};

  	// bc
  	const PortPins_t one[] = {
  			{ GPIOB, GPIO_PIN_3 | GPIO_PIN_5 }
  	};

  	// abged - without fc
  	const PortPins_t two[] = {
  			{ GPIOB, GPIO_PIN_10|GPIO_PIN_3|GPIO_PIN_4 },
				{ GPIOA, GPIO_PIN_9|GPIO_PIN_10 }
  	};

  	// abcdg - without fe
  	const PortPins_t three[] = {
  			{ GPIOB, GPIO_PIN_3|GPIO_PIN_4|GPIO_PIN_5 },
				{ GPIOA, GPIO_PIN_9|GPIO_PIN_10 }
  	};

  	// fgbc - without dea
  	const PortPins_t four[] = {
  			{ GPIOB, GPIO_PIN_3|GPIO_PIN_5 },
				{ GPIOA, GPIO_PIN_8|GPIO_PIN_9 }
  	};

  	// afgcd - without eb
  	const PortPins_t five[] = {
  			{ GPIOB, GPIO_PIN_4|GPIO_PIN_5 },
				{ GPIOA, GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10 }
  	};

  	// afedcg - without b
  	const PortPins_t six[] = {
  			{ GPIOB, GPIO_PIN_10|GPIO_PIN_4|GPIO_PIN_5 },
				{ GPIOC, GPIO_PIN_7 },
				{ GPIOA, GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10 }
  	};

  	// abc - without
  	const PortPins_t seven[] = {
  			{ GPIOB, GPIO_PIN_3|GPIO_PIN_5 },
				{ GPIOA, GPIO_PIN_10 }
  	};

  	// all
  	const PortPins_t eight[] = {
  			{ GPIOB, GPIO_PIN_10|GPIO_PIN_3|GPIO_PIN_4|GPIO_PIN_5 },
				{ GPIOA, GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10 }
  	};

  	// afbdcg - without e
  	const PortPins_t nine[] = {
  			{ GPIOB, GPIO_PIN_3|GPIO_PIN_4|GPIO_PIN_5 },
				{ GPIOC, GPIO_PIN_7 },
				{ GPIOA, GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10 }
  	};


  	const ListPorts_t listPort[] = {
  			{ noll, ARRAY_LEN(noll) },
				{ one, ARRAY_LEN(one) },
				{ two, ARRAY_LEN(two) },
				{ three, ARRAY_LEN(three) },
				{ four, ARRAY_LEN(four) },
				{ five, ARRAY_LEN(five) },
				{ six, ARRAY_LEN(six) },
				{ seven, ARRAY_LEN(seven) },
				{ eight, ARRAY_LEN(eight) },
				{ nine, ARRAY_LEN(nine) }
  	};

  	for (int i = 0; i < ARRAY_LEN(listPort); i++) {
  		const ListPorts_t value = listPort[i];

  		show_number(value.portPin, value.size);
  	}
  	for (int i = ARRAY_LEN(listPort) - 2; i > 0; i--) {
			const ListPorts_t value = listPort[i];

			show_number(value.portPin, value.size);
		}
  	*/


		// use show_number_switch
//  	for(int i = 0; i <= 9; i++){
//  		show_number_switch(i);
//  		HAL_Delay(1000);
//  	}
//
//
//  	for(int i = 8; i > 0; i--){
//  		show_number_switch(i);
//  		HAL_Delay(1000);
//  	}



  	// one way how to handle button bounce (debouncing) - make a delay 6ms + empty while
		/* if (!HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_0)) {
			// do nothing; just wait when the button is not clicked anymore
			while (!HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_0))
				;

			num = num > 8  ? 0 : num + 1 ;

			show_number_switch(num);
			HAL_Delay(6);
		}*/

  	// one way how to handle button bounce (debouncing) - use old/new states of the button
		/* new_button_state = HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_0);

		if (new_button_state != old_button_state) {
			HAL_Delay(6);

			new_button_state = HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_0);
		}

		if (new_button_state == 0 && old_button_state == 1) {
			num = num > 8  ? 0 : num + 1 ;
			show_number_switch(num);
		}

		old_button_state = new_button_state;*/

  	new_button_state = debounce(old_button_state);

  	if (new_button_state == false && old_button_state == true) {
			num = num > 8  ? 0 : num + 1 ;
			show_number_switch(num);
		}

  	old_button_state = new_button_state;


    // All RESET
//    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10|GPIO_PIN_3|GPIO_PIN_4|GPIO_PIN_5, 0);
//    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, 0);
//    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10, 0);

//  	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_10, 0); // a
//  	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_3, 1); // b
//  	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, 1); // c
//  	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, 0); // d
//  	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10, 0); // e
//  	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, 1); // f
//  	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_9, 1); // g
//  	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, 0); // dp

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
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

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

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void show_number(const PortPins_t *listPP, size_t sizeList) {
	for (size_t i = 0; i < sizeList; i++){
		HAL_GPIO_WritePin(listPP[i].port, listPP[i].pins, 1);
	}

	HAL_Delay(1000);

	for (size_t i = 0; i < sizeList; i++){
		HAL_GPIO_WritePin(listPP[i].port, listPP[i].pins, 0);
	}
}

bool debounce (bool old) {
	bool new = HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_0);

	if (new != old) {
		HAL_Delay(6);

		new = HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_0);
	}

	return new;
}

void show_number_switch(int num) {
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
