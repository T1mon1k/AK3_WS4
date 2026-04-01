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

#include <string.h>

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
UART_HandleTypeDef huart3;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART3_UART_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

// Примітка: 7-сегментний індикатор активний по низькому рівню.
// Тому для ввімкнення сегмента використовується GPIO_PIN_RESET, а для вимкнення — GPIO_PIN_SET.
void clearDisplay(void)	// Функція для повного очищення 7-сегментного індикатора
{
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1 | GPIO_PIN_3 | GPIO_PIN_5 | GPIO_PIN_7, GPIO_PIN_SET); // Встановлюємо високий рівень на пінах PA1, PA3, PA5, PA7, тим самим вимикаємо відповідні сегменти/крапку
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3 | GPIO_PIN_5, GPIO_PIN_SET); // Встановлюємо високий рівень на пінах PE3 і PE5, вимикаючи ще два сегменти
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13 | GPIO_PIN_15, GPIO_PIN_SET); // Встановлюємо високий рівень на пінах PC13 і PC15, вимикаючи решту сегментів
}

void showDigit(uint8_t digit) // Функція для відображення цифри від 0 до 9 на індикаторі
{
    clearDisplay(); // Спочатку очищаємо індикатор, щоб прибрати попередню цифру

    switch (digit) // Перевіряємо, яку саме цифру треба показати
    {
        case 0:	// Якщо потрібно показати цифру 0
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOE, GPIO_PIN_5, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);
            break;

        case 1: // Якщо потрібно показати цифру 1
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET);
            break;

        case 2:	// Якщо потрібно показати цифру 2
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOE, GPIO_PIN_5, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOC, GPIO_PIN_15, GPIO_PIN_RESET);
            break;

        case 3: // Якщо потрібно показати цифру 3
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOC, GPIO_PIN_15, GPIO_PIN_RESET);
            break;

        case 4: // Якщо потрібно показати цифру 4
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOC, GPIO_PIN_15, GPIO_PIN_RESET);
            break;

        case 5: // Якщо потрібно показати цифру 5
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOC, GPIO_PIN_15, GPIO_PIN_RESET);
            break;

        case 6:	// Якщо потрібно показати цифру 6
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOE, GPIO_PIN_5, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOC, GPIO_PIN_15, GPIO_PIN_RESET);
            break;

        case 7: // Якщо потрібно показати цифру 7
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET);
            break;

        case 8: // Якщо потрібно показати цифру 8
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOE, GPIO_PIN_5, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOC, GPIO_PIN_15, GPIO_PIN_RESET);
            break;

        case 9: // Якщо потрібно показати цифру 9
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOC, GPIO_PIN_15, GPIO_PIN_RESET);
            break;
    }
}

void setDot(uint8_t state) // Функція для керування крапкою індикатора
{
    if (state) // Якщо state не нуль, тобто крапку треба увімкнути
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_RESET);
    else // Інакше крапку треба вимкнути
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_SET);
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
  MX_USART3_UART_Init();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  clearDisplay(); // Очищаємо 7-сегментний індикатор перед початком роботи програми
  HAL_UART_Transmit(&huart3, (uint8_t *)"READY\r\n", strlen("READY\r\n"), 100); // Надсилаємо через UART повідомлення "READY", щоб показати, що плата запустилась і готова приймати команди

  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

	  uint8_t rcvBuf[1]; // Створюємо буфер на 1 байт для прийому одного символу через UART
	  HAL_StatusTypeDef result; // Змінна для збереження результату роботи функції прийому даних

	  result = HAL_UART_Receive(&huart3, rcvBuf, 1, 10); // Пробуємо прийняти 1 байт через UART3 з таймаутом 10 мс

	  if (result == HAL_OK) // Якщо символ успішно отримано
	  {
		  switch (rcvBuf[0]) // Аналізуємо перший отриманий символ
		  {
		      case '0': // Якщо отримано символ '0'
		          showDigit(0); // Виводимо цифру 0 на 7-сегментний індикатор
		          setDot(0); // Вимикаємо десяткову крапку
		          HAL_UART_Transmit(&huart3, (uint8_t *)"\r\n - Digit 0\r\n", strlen("\r\n - Digit 0\r\n"), 100); // Надсилаємо повідомлення про показ цифри 0
		          break;

		      case '1':
		          showDigit(1);
		          setDot(0); // Вимикаємо десяткову крапку
		          HAL_UART_Transmit(&huart3, (uint8_t *)"\r\n - Digit 1\r\n", strlen("\r\n - Digit 1\r\n"), 100); // Надсилаємо повідомлення про показ цифри 1
		          break;

		      case '2':
		          showDigit(2);
		          setDot(0); // Вимикаємо десяткову крапку
		          HAL_UART_Transmit(&huart3, (uint8_t *)"\r\n - Digit 2\r\n", strlen("\r\n - Digit 2\r\n"), 100);// Надсилаємо повідомлення про показ цифри 2
		          break;

		      case '3':
		          showDigit(3);
		          setDot(0); // Вимикаємо десяткову крапку
		          HAL_UART_Transmit(&huart3, (uint8_t *)"\r\n - Digit 3\r\n", strlen("\r\n - Digit 3\r\n"), 100); // Надсилаємо повідомлення про показ цифри 3
		          break;

		      case '4':
		          showDigit(4);
		          setDot(0); // Вимикаємо десяткову крапку
		          HAL_UART_Transmit(&huart3, (uint8_t *)"\r\n - Digit 4\r\n", strlen("\r\n - Digit 4\r\n"), 100); // Надсилаємо повідомлення про показ цифри 4
		          break;

		      case '5':
		          showDigit(5);
		          setDot(0); // Вимикаємо десяткову крапку
		          HAL_UART_Transmit(&huart3, (uint8_t *)"\r\n - Digit 5\r\n", strlen("\r\n - Digit 5\r\n"), 100); // Надсилаємо повідомлення про показ цифри 5
		          break;

		      case '6':
		          showDigit(6);
		          setDot(0); // Вимикаємо десяткову крапку
		          HAL_UART_Transmit(&huart3, (uint8_t *)"\r\n - Digit 6\r\n", strlen("\r\n - Digit 6\r\n"), 100); // Надсилаємо повідомлення про показ цифри 6
		          break;

		      case '7':
		          showDigit(7);
		          setDot(0); // Вимикаємо десяткову крапку
		          HAL_UART_Transmit(&huart3, (uint8_t *)"\r\n - Digit 7\r\n", strlen("\r\n - Digit 7\r\n"), 100); // Надсилаємо повідомлення про показ цифри 7
		          break;

		      case '8':
		          showDigit(8);
		          setDot(0); // Вимикаємо десяткову крапку
		          HAL_UART_Transmit(&huart3, (uint8_t *)"\r\n - Digit 8\r\n", strlen("\r\n - Digit 8\r\n"), 100); // Надсилаємо повідомлення про показ цифри 8
		          break;

		      case '9':
		          showDigit(9);
		          setDot(0); // Вимикаємо десяткову крапку
		          HAL_UART_Transmit(&huart3, (uint8_t *)"\r\n - Digit 9\r\n", strlen("\r\n - Digit 9\r\n"), 100); // Надсилаємо повідомлення про показ цифри 9
		          break;

		      case 'q':
		      case 'Q':
		          HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_12);
		          HAL_UART_Transmit(&huart3, (uint8_t *)"\r\n - GREEN toggled\r\n", strlen("\r\n - GREEN toggled\r\n"), 100); // Надсилаємо повідомлення про перемикання зеленого світлодіода
		          break;

		      case 'w':
		      case 'W':
		          HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_13);
		          HAL_UART_Transmit(&huart3, (uint8_t *)"\r\n - ORANGE toggled\r\n", strlen("\r\n - ORANGE toggled\r\n"), 100); // Надсилаємо повідомлення про перемикання помаранчевого світлодіода
		          break;

		      case 'e':
		      case 'E':
		          HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_14);
		          HAL_UART_Transmit(&huart3, (uint8_t *)"\r\n - RED toggled\r\n", strlen("\r\n - RED toggled\r\n"), 100); // Надсилаємо повідомлення про перемикання червоного світлодіода
		          break;

		      case 'r':
		      case 'R':
		          HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_15);
		          HAL_UART_Transmit(&huart3, (uint8_t *)"\r\n - BLUE toggled\r\n", strlen("\r\n - BLUE toggled\r\n"), 100); // Надсилаємо повідомлення про перемикання синього світлодіода
		          break;

		      case 't':
		      case 'T':
		          HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15, GPIO_PIN_SET); // Вмикаємо всі користувацькі світлодіоди
		          HAL_UART_Transmit(&huart3, (uint8_t *)"\r\n - ALL USER LEDs ON\r\n", strlen("\r\n - ALL USER LEDs ON\r\n"), 100); // Надсилаємо повідомлення про ввімкнення всіх світлодіодів
		          break;

		      case 'y':
		      case 'Y':
		          HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15, GPIO_PIN_RESET); // Вимикаємо всі користувацькі світлодіоди
		          HAL_UART_Transmit(&huart3, (uint8_t *)"\r\n - ALL USER LEDs OFF\r\n", strlen("\r\n - ALL USER LEDs OFF\r\n"), 100); // Надсилаємо повідомлення про вимкнення всіх світлодіодів
		          break;

		      case 'c':
		      case 'C':
		          clearDisplay();// Очищаємо 7-сегментний індикатор
		          setDot(0); // Вимикаємо десяткову крапку
		          HAL_UART_Transmit(&huart3, (uint8_t *)"\r\n - Clear\r\n", strlen("\r\n - Clear\r\n"), 100); // Надсилаємо повідомлення про очищення індикатора
		          break;

		      default: // Якщо отримано невідому команду
		          HAL_UART_Transmit(&huart3, (uint8_t *)"\r\n - UnexpCmd\r\n", strlen("\r\n - UnexpCmd\r\n"), 100); // Надсилаємо повідомлення про неочікувану команду
		          setDot(1); // Вмикаємо десяткову крапку
		          break;
		  }
	  }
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
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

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
  * @brief USART3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART3_UART_Init(void)
{

  /* USER CODE BEGIN USART3_Init 0 */

  /* USER CODE END USART3_Init 0 */

  /* USER CODE BEGIN USART3_Init 1 */

  /* USER CODE END USART3_Init 1 */
  huart3.Instance = USART3;
  huart3.Init.BaudRate = 19200;
  huart3.Init.WordLength = UART_WORDLENGTH_8B;
  huart3.Init.StopBits = UART_STOPBITS_1;
  huart3.Init.Parity = UART_PARITY_NONE;
  huart3.Init.Mode = UART_MODE_TX_RX;
  huart3.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart3.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart3) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART3_Init 2 */

  /* USER CODE END USART3_Init 2 */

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
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3|GPIO_PIN_5, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13|GPIO_PIN_15, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1|GPIO_PIN_3|GPIO_PIN_5|GPIO_PIN_7, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15, GPIO_PIN_RESET);

  /*Configure GPIO pins : PE3 PE5 */
  GPIO_InitStruct.Pin = GPIO_PIN_3|GPIO_PIN_5;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pins : PC13 PC15 */
  GPIO_InitStruct.Pin = GPIO_PIN_13|GPIO_PIN_15;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : PA1 PA3 PA5 PA7 */
  GPIO_InitStruct.Pin = GPIO_PIN_1|GPIO_PIN_3|GPIO_PIN_5|GPIO_PIN_7;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PD12 PD13 PD14 PD15 */
  GPIO_InitStruct.Pin = GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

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
