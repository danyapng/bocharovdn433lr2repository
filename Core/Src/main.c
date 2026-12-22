/* USER CODE BEGIN Header */
/*
 * Двусторонний обмен данными между USART1 и USART2
 * USART1 RX -> RingBuffer 1 -> USART2 TX
 * USART2 RX -> RingBuffer 2 -> USART1 TX
 */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "ringbuffer.h"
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
/* Буфер передачи USART1 -> USART2 */
RingBuffer_t buffer_1_to_2 = {0};

/* Буфер передачи USART2 -> USART1 */
RingBuffer_t buffer_2_to_1 = {0};

/* Переменные для приёма одного байта */
uint8_t rx_byte_usart1;
uint8_t rx_byte_usart2;

/* Счётчики потерянных байтов */
volatile uint32_t overflow_usart1 = 0;
volatile uint32_t overflow_usart2 = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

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
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();

  /* USER CODE BEGIN 2 */
  /* Инициализация кольцевых буферов */
  RingBuffer_Init(&buffer_1_to_2);
  RingBuffer_Init(&buffer_2_to_1);

  /* Запускаем приём одного байта через USART1 */
  HAL_UART_Receive_IT(&huart1, &rx_byte_usart1, 1);

  /* Запускаем приём одного байта через USART2 */
  HAL_UART_Receive_IT(&huart2, &rx_byte_usart2, 1);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
      uint8_t tx_byte;

      /* USART1 RX -> USART2 TX */
      if (RingBuffer_Read(&buffer_1_to_2, &tx_byte))
      {
          HAL_UART_Transmit(&huart2, &tx_byte, 1, 100);
      }

      /* USART2 RX -> USART1 TX */
      if (RingBuffer_Read(&buffer_2_to_1, &tx_byte))
      {
          HAL_UART_Transmit(&huart1, &tx_byte, 1, 100);
      }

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
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* Вызывается после приёма одного байта */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    /* Если байт пришёл через USART1 */
    if (huart->Instance == USART1)
    {
        /* Записываем его в буфер USART1 -> USART2 */
        if (!RingBuffer_Write(&buffer_1_to_2, rx_byte_usart1))
        {
            overflow_usart1++;
        }

        /* Снова запускаем приём USART1 */
        HAL_UART_Receive_IT(&huart1, &rx_byte_usart1, 1);
    }

    /* Если байт пришёл через USART2 */
    else if (huart->Instance == USART2)
    {
        /* Записываем его в буфер USART2 -> USART1 */
        if (!RingBuffer_Write(&buffer_2_to_1, rx_byte_usart2))
        {
            overflow_usart2++;
        }

        /* Снова запускаем приём USART2 */
        HAL_UART_Receive_IT(&huart2, &rx_byte_usart2, 1);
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
