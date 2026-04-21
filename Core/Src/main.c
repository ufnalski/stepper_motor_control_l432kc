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
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include <stdio.h>

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

#define DELTA_T 10000  // us

//#define USE_SERIAL_PLOTTER

#ifdef __GNUC__
/* With GCC/RAISONANCE, small printf (option LD Linker->Libraries->Small printf
 set to 'Yes') calls __io_putchar() */
#define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
#else
#define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)
#endif /* __GNUC__ */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

float systick_time;  // for serial plotter

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

void Delay_us(uint32_t _delay);
void FullSteppingOnePhase(void);
void FullSteppingTwoPhases(void);
void HalfStepping(void);

PUTCHAR_PROTOTYPE
{
	HAL_UART_Transmit(&huart2, (uint8_t*) &ch, 1, 0xFFFF);

	return ch;
}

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
	MX_USART2_UART_Init();
	MX_TIM2_Init();
	/* USER CODE BEGIN 2 */
	HAL_TIM_Base_Start(&htim2);

	HAL_GPIO_WritePin(PHASE_A_GPIO_Port, PHASE_A_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(PHASE_B_GPIO_Port, PHASE_B_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(PHASE_C_GPIO_Port, PHASE_C_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(PHASE_D_GPIO_Port, PHASE_D_Pin, GPIO_PIN_RESET);

	/* USER CODE END 2 */

	/* Infinite loop */
	/* USER CODE BEGIN WHILE */
	while (1)
	{

//		FullSteppingOnePhase();
//		FullSteppingTwoPhases();
		HalfStepping();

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
	RCC_OscInitTypeDef RCC_OscInitStruct =
	{ 0 };
	RCC_ClkInitTypeDef RCC_ClkInitStruct =
	{ 0 };

	/** Configure the main internal regulator output voltage
	 */
	if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
	{
		Error_Handler();
	}

	/** Configure LSE Drive Capability
	 */
	HAL_PWR_EnableBkUpAccess();
	__HAL_RCC_LSEDRIVE_CONFIG(RCC_LSEDRIVE_LOW);

	/** Initializes the RCC Oscillators according to the specified parameters
	 * in the RCC_OscInitTypeDef structure.
	 */
	RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_LSE
			| RCC_OSCILLATORTYPE_MSI;
	RCC_OscInitStruct.LSEState = RCC_LSE_ON;
	RCC_OscInitStruct.MSIState = RCC_MSI_ON;
	RCC_OscInitStruct.MSICalibrationValue = 0;
	RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_6;
	RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
	RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_MSI;
	RCC_OscInitStruct.PLL.PLLM = 1;
	RCC_OscInitStruct.PLL.PLLN = 16;
	RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV7;
	RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
	RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
	if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
	{
		Error_Handler();
	}

	/** Initializes the CPU, AHB and APB buses clocks
	 */
	RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
			| RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
	RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
	RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
	RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
	RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

	if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
	{
		Error_Handler();
	}

	/** Enable MSI Auto calibration
	 */
	HAL_RCCEx_EnableMSIPLLMode();
}

/* USER CODE BEGIN 4 */

void Delay_us(uint32_t _delay)
{
	uint32_t _start = TIM2->CNT;
	while ((TIM2->CNT - _start) < 32 * _delay)
	{
#ifdef USE_SERIAL_PLOTTER
		// Web Serial Plotter (sekigon-gonnoc)
		// https://github.com/sekigon-gonnoc/web-serial-plotter
		systick_time = ((float) HAL_GetTick()) / 1000.0f;
		printf(
				"Systick_time:%.2f,Phase_A:%d,Phase_B:%d,Phase_C:%d,Phase_D:%d\r\n",
				systick_time, HAL_GPIO_ReadPin(PHASE_A_GPIO_Port, PHASE_A_Pin),
				HAL_GPIO_ReadPin(PHASE_B_GPIO_Port, PHASE_B_Pin),
				HAL_GPIO_ReadPin(PHASE_C_GPIO_Port, PHASE_C_Pin),
				HAL_GPIO_ReadPin(PHASE_D_GPIO_Port, PHASE_D_Pin));
#else
		__NOP();
#endif
	}
}

// https://motioncontrolproducts.com/resources/guide-to-stepper-motor-theory
void FullSteppingOnePhase(void)
{
	HAL_GPIO_WritePin(PHASE_A_GPIO_Port, PHASE_A_Pin, GPIO_PIN_SET);
	Delay_us(DELTA_T);
	HAL_GPIO_WritePin(PHASE_A_GPIO_Port, PHASE_A_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(PHASE_B_GPIO_Port, PHASE_B_Pin, GPIO_PIN_SET);
	Delay_us(DELTA_T);
	HAL_GPIO_WritePin(PHASE_B_GPIO_Port, PHASE_B_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(PHASE_C_GPIO_Port, PHASE_C_Pin, GPIO_PIN_SET);
	Delay_us(DELTA_T);
	HAL_GPIO_WritePin(PHASE_C_GPIO_Port, PHASE_C_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(PHASE_D_GPIO_Port, PHASE_D_Pin, GPIO_PIN_SET);
	Delay_us(DELTA_T);
	HAL_GPIO_WritePin(PHASE_D_GPIO_Port, PHASE_D_Pin, GPIO_PIN_RESET);
}

void FullSteppingTwoPhases(void)
{
	HAL_GPIO_WritePin(PHASE_A_GPIO_Port, PHASE_A_Pin, GPIO_PIN_SET);

	HAL_GPIO_WritePin(PHASE_B_GPIO_Port, PHASE_B_Pin, GPIO_PIN_SET);
	Delay_us(DELTA_T);
	HAL_GPIO_WritePin(PHASE_A_GPIO_Port, PHASE_A_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(PHASE_C_GPIO_Port, PHASE_C_Pin, GPIO_PIN_SET);
	Delay_us(DELTA_T);
	HAL_GPIO_WritePin(PHASE_B_GPIO_Port, PHASE_B_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(PHASE_D_GPIO_Port, PHASE_D_Pin, GPIO_PIN_SET);
	Delay_us(DELTA_T);
	HAL_GPIO_WritePin(PHASE_C_GPIO_Port, PHASE_C_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(PHASE_A_GPIO_Port, PHASE_A_Pin, GPIO_PIN_SET);
	Delay_us(DELTA_T);
	HAL_GPIO_WritePin(PHASE_D_GPIO_Port, PHASE_D_Pin, GPIO_PIN_RESET);
}

void HalfStepping(void)
{
	HAL_GPIO_WritePin(PHASE_D_GPIO_Port, PHASE_D_Pin, GPIO_PIN_RESET);

	HAL_GPIO_WritePin(PHASE_A_GPIO_Port, PHASE_A_Pin, GPIO_PIN_SET);
	Delay_us(DELTA_T);
	HAL_GPIO_WritePin(PHASE_B_GPIO_Port, PHASE_B_Pin, GPIO_PIN_SET);
	Delay_us(DELTA_T);
	HAL_GPIO_WritePin(PHASE_A_GPIO_Port, PHASE_A_Pin, GPIO_PIN_RESET);
	Delay_us(DELTA_T);
	HAL_GPIO_WritePin(PHASE_C_GPIO_Port, PHASE_C_Pin, GPIO_PIN_SET);
	Delay_us(DELTA_T);
	HAL_GPIO_WritePin(PHASE_B_GPIO_Port, PHASE_B_Pin, GPIO_PIN_RESET);
	Delay_us(DELTA_T);
	HAL_GPIO_WritePin(PHASE_D_GPIO_Port, PHASE_D_Pin, GPIO_PIN_SET);
	Delay_us(DELTA_T);
	HAL_GPIO_WritePin(PHASE_C_GPIO_Port, PHASE_C_Pin, GPIO_PIN_RESET);
	Delay_us(DELTA_T);
	HAL_GPIO_WritePin(PHASE_A_GPIO_Port, PHASE_A_Pin, GPIO_PIN_SET);
	Delay_us(DELTA_T);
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
