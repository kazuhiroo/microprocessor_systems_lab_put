/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "eth.h"
#include "i2c.h"
#include "usart.h"
#include "usb_otg.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "arm_math.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
#define N 4
#define N_samples 1000
#define N_fir 9
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
float32_t A_data[N*N] = {
    1.0f,  2.0f,  3.0f,  4.0f,
    5.0f,  6.0f,  7.0f,  8.0f,
    2.0f,  1.0f,  3.0f,  1.0f,
    4.0f,  2.0f,  1.0f,  3.0f
};

float32_t x_data[N] = {
    1.0f,
    2.0f,
    3.0f,
    4.0f
};

float32_t y_ref[N];
float32_t y_cmsis[N];

char UART_Message[] = {};

float32_t samples[N_samples];
float32_t fir_coeff[N_fir+1];

float32_t y_ref_fir[N];
float32_t y_cmsis_fir[N];
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void reference_mul(void){
	for(int i =0; i<N; i++){
		y_ref[i] = 0;
		for(int j = 0; j<N; j++){
			y_ref[i] += A_data[N*i + j]*x_data[j];
		}
	}
	//printing
	printf("[%.6f, %.6f, %.6f, %.6f]\r\n",
	           y_ref[0], y_ref[1], y_ref[2], y_ref[3]);
}

void cmsis_mul(void){
	arm_matrix_instance_f32 A;
	arm_mat_init_f32(&A, N, N, A_data);

	arm_matrix_instance_f32 x;
	arm_mat_init_f32(&x, N, 1, x_data);

	arm_matrix_instance_f32 y;
	arm_mat_init_f32(&y, N, 1, y_cmsis);

	arm_mat_mult_f32(&A, &x, &y);
}

float32_t RMSE(const float32_t* y , const float32_t* yref , const uint32_t len){
	float32_t err [len];
	arm_sub_f32(yref, y, err, len);
	float32_t rmse;
	arm_rms_f32(err,len,&rmse);
	return rmse;
}

void uart_print_float(float32_t f){
    char buf[32];
    snprintf(buf, sizeof(buf), "%.6f\r\n", f);
    HAL_UART_Transmit(&huart3, (uint8_t*)buf, strlen(buf), HAL_MAX_DELAY);
}

void generate_samples(int max){
	for(int i = 0; i < N_samples; i++){
		samples[i] = ((float)rand() / (float)RAND_MAX) * 2.0f * max - max; // zakres [-max, max]
	}
}

void generate_coeff(void){
	for(int i = 0; i <= N_fir; i++){
		fir_coeff[i] = 1.0f / (N_fir + 1);  // średniowy filtr FIR, float
	}
}

void reference_fir(void){
	for(int n = 0; n < N_samples; n++){
	    y_ref_fir[n] = 0.0f;
	    for(int k = 0; k <= N_fir; k++){
	        if(n - k >= 0)
	            y_ref_fir[n] += fir_coeff[k] * samples[n - k];
	    }
	}
}

void cmsis_fir(void){
	arm_fir_instance_f32 S;
	float32_t fir_state[N_samples + N_fir]; // stan filtra

	arm_fir_init_f32(&S, N_fir + 1, fir_coeff, fir_state, N_samples);
	arm_fir_f32(&S, samples, y_cmsis_fir, N_samples);
}

void output2csv(char* name, float32_t* y, int len){
    char filename[64];
    snprintf(filename, sizeof(filename), "%s.csv", name);  // np. reference_fir.csv

    FILE *f = fopen(filename, "w");
    if(f == NULL){
        printf("Nie można otworzyć pliku %s do zapisu!\r\n", filename);
        return;
    }

    for(int i = 0; i < len; i++){
        fprintf(f, "%.6f\n", y[i]);  // tylko wartość, jedna na linię
    }

    fclose(f);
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
  MX_ETH_Init();
  MX_I2C1_Init();
  MX_USART3_UART_Init();
  MX_USB_OTG_FS_PCD_Init();
  /* USER CODE BEGIN 2 */
//  reference_mul();
//  cmsis_mul();

//  float32_t error = RMSE(y_cmsis, y_ref, N);
//  printf("RMSE = %.6f\r\n", error);
//
//  uart_print_float(error);


  srand(12345);
  generate_samples(5);
  generate_coeff();

  reference_fir();
  cmsis_fir();

  output2csv("reference_fir", y_ref_fir, N_samples);
  output2csv("cmsis_fir", y_cmsis_fir, N_samples);

  float32_t error = RMSE(y_cmsis_fir, y_ref_fir, N_samples);
  uart_print_float(error);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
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

  /** Configure LSE Drive Capability
  */
  HAL_PWR_EnableBkUpAccess();

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_BYPASS;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 72;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 3;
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
