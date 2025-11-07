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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "lcd43.h"
#include "stdlib.h"
#include "i2c_er.h"

#include "ssd1306_custom.h"
#include "gps_nmea.h"
#include "e32.h"

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
// 7-бітна адреса пристрою: 0x58 (тобто 0xB0 >> 1)
#define NUM_WRITES_1 27
#define NUM_WRITES_2 60
#define NUM_WRITES_3 9
#define NUM_WRITES_4 12//12
#define NUM_WRITES_5 12
#define I2C_DEVICE_ADDR  0x5F << 1  // HAL очікує 8-бітну адресу
#define REGISTER_ADDR    0xC6       // Регістр для читання
#define EXPECTED_VALUE   0x42 //перевіряєме значення читаючого регістра

extern I2C_HandleTypeDef hi2c1; // Якщо ви використовуєте I2C1
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;

UART_HandleTypeDef huart1;
UART_HandleTypeDef huart2;
UART_HandleTypeDef huart3;

/* USER CODE BEGIN PV */
static uint8_t rxByte;
// Структура одного запису
typedef struct {
    uint8_t device_address;  // 7-бітна адреса (наприклад, 0x58)
    uint8_t register_address;
    uint8_t data;
} I2C_WriteCommand;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_USART3_UART_Init(void);
/* USER CODE BEGIN PFP */
void Execute_I2C_WriteSequence_1(void);
void Execute_I2C_WriteSequence_2(void);
void Execute_I2C_WriteSequence_3(void);
void Execute_I2C_WriteSequence_4(void);
void Execute_I2C_WriteSequence_5(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */

/* NMEA буфер */
#define NMEA_BUF_LEN 128
static char nmea_buf[NMEA_BUF_LEN];
static volatile uint16_t nmea_pos = 0;
static uint8_t uart2_rx_byte;

/* Прототипи локальних функцій */
static double nmea_to_deg(const char *s);
static void process_nmea_sentence(const char *s);
static void show_gps_on_oled(double lat, char lat_dir, double lon, char lon_dir, double alt, int sats, const char *utc_time);
//static void nmea_start_rx(void);
static void nmea_start_rx(void);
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
  __HAL_RCC_I2C1_CLK_ENABLE();  /////////////////////////////////!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
       HAL_Delay(100);
       __HAL_RCC_I2C1_FORCE_RESET();
       HAL_Delay(100);
       __HAL_RCC_I2C1_RELEASE_RESET();
       HAL_Delay(100);
  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C1_Init();
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
  MX_USART3_UART_Init();
  /* USER CODE BEGIN 2 */

//  ssd1306Begin(SSD1306_EXTERNALVCC, &hi2c1, 131, 64);
//  clearDisplay();
//  setFont(&Font_16x26);
//  printString(43, 19, "OK");
//  SSD1306_UpdateScreen();
//  HAL_Delay(500);
//  ssd1306_init();
//  ssd1306_clear();
//  HAL_Delay(100);
//  ssd1306_test_pattern();
//  ssd1306_init();
//  ssd1306_clear();
////  setFont(&Font_16x26);
////  printString(43, 19, "OK2");
////  ssd1306_write_string(43, 19, "Hello STM32!");
//  ssd1306_write_string(0, 0, "Hello");
////  ssd1306_write_string(0, 50, "SSD1306 I2C test");


//  	  GPS_Init();

      /* Запускаємо перший прийом байта у прериванні */
//      HAL_UART_Receive_IT(&huart2, &rxByte, 1);

//      ssd1306_init();
//      ssd1306_clear();

//      ssd1306_write_string(0, 0, "GPS: init...");
      /* Почати прийом байта UART2 у режимі переривань */
	  nmea_start_rx();
      /* Вивід 2 рядків прикладу */
//      ssd1306_write_string(0, 0, "Hello STM32!");
//      ssd1306_write_string(0, 1, "SSD1306 I2C demo");
//      ssd1306_write_string(0, 2, "GPS DATA:");
//      ssd1306_write_string(0, 3, "----------------");
//      ssd1306_write_string(0, 4, "Lat: 99.8397 N");
//      ssd1306_write_string(0, 5, "Lon: 94.0297 E");
//      ssd1306_write_string(0, 6, "Alt: 296 m");
//      ssd1306_write_string(0, 7, "----------------");
	  E32_RegisterUart(&huart3);
	  E32_Init(); /* встановити 0 0 режим, якщо пiни присутні */

	    const char msg[] = "Hello from STM32F103 via E32\r\n";
      /* За потреби: змінюйте контраст та інші параметри */
      while (1) {
//          GPS_Process();
//          if (gps_new_flag) {
//              float lat, lon, alt;
//              if (GPS_GetLastPosition(&lat, &lon, &alt)) {
//                  Display_ShowCoordinates(lat, lon, alt);
//              }
//              gps_new_flag = 0;
//          }
    	  /* Якщо AUX підключений, можна чекати готовності */
    	      E32_WaitAux(200);

    	      if (E32_SendPayload((uint8_t*)msg, strlen(msg)) != HAL_OK)
    	      {
    	        Error_Handler();
    	      }

    	      HAL_Delay(5000);
      }


  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
//  while (1)
//  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
//	  clearDisplay();
//	  setFont(&Font_16x26);
//	  printString(43, 19, "OK1");
//	  SSD1306_UpdateScreen();
//	  HAL_Delay(500);
//	  clearDisplay();
//	  setFont(&Font_16x26);
//	  printString(43, 19, "OK2");
//	  SSD1306_UpdateScreen();
//	  HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13); // LED on PC13
//	  HAL_Delay(3000); // 500 ms
//  }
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
  hi2c1.Init.ClockSpeed = 400000;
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
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 9600;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

static void MX_USART3_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart3.Instance = USART3;
  huart3.Init.BaudRate = 9600;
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
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}
/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
/* Запуск прийому байта */
static void nmea_start_rx(void) {
    HAL_UART_Receive_IT(&huart2, &uart2_rx_byte, 1);
}

/* Перетворення NMEA ddmm.mmmm -> десяткові градуси */
static double nmea_to_deg(const char *s) {
    if (s == NULL || s[0] == '\0') return NAN;
    double v = atof(s);
    int deg = (int)(v / 100.0);
    double minutes = v - (deg * 100);
    return deg + minutes / 60.0;
}

/* UART callback - викликається при кожному прийнятому байті */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
    if (huart->Instance == huart2.Instance) {
        /* Новий рядок починається з '$' */
        if (uart2_rx_byte == '$') {
            nmea_pos = 0;
            nmea_buf[nmea_pos++] = (char)uart2_rx_byte;
        } else {
            if (nmea_pos < NMEA_BUF_LEN - 1) {
                nmea_buf[nmea_pos++] = (char)uart2_rx_byte;
            }
        }

        /* Якщо прийшов LF -> кінець рядка */
        if (uart2_rx_byte == '\n') {
            nmea_buf[nmea_pos] = '\0';
            process_nmea_sentence(nmea_buf);
            nmea_pos = 0;
        }

        /* Продовжити прийом наступного байта */
        HAL_UART_Receive_IT(&huart2, &uart2_rx_byte, 1);
    }
}

/* Обробка одного NMEA рядка (GGA або RMC) */
static void process_nmea_sentence(const char *s) {
    if (s == NULL || s[0] == '\0') return;

    /* Швидка фільтрація: цікавлять GGA або RMC */
    if (strstr(s, "GGA") || strstr(s, "GNGGA") || strstr(s, "GPGGA")) {
        char copy[NMEA_BUF_LEN];
        strncpy(copy, s, NMEA_BUF_LEN);
        char *fields[20];
        int f = 0;
        char *tok = strtok(copy, ",");
        while (tok && f < 20) { fields[f++] = tok; tok = strtok(NULL, ","); }

        /* Поля GGA: 1=time,2=lat,3=N/S,4=lon,5=E/W,6=fix,7=sats,9=alt */
        if (f > 9 && fields[2] && fields[4] && fields[6]) {
            if (fields[2][0] != '\0' && fields[4][0] != '\0' && fields[6][0] != '0') {
                double lat = nmea_to_deg(fields[2]);
                double lon = nmea_to_deg(fields[4]);
                if (fields[3][0] == 'S') lat = -lat;
                if (fields[5][0] == 'W') lon = -lon;
                double alt = atof(fields[9]);
                int sats = atoi(fields[7]);
                char utc[16] = "---";
                if (fields[1] && strlen(fields[1]) >= 6) {
                    snprintf(utc, sizeof(utc), "%.2s:%.2s:%.2s", fields[1], fields[1]+2, fields[1]+4);
                }
                show_gps_on_oled(lat, (lat>=0)?'N':'S', lon, (lon>=0)?'E':'W', alt, sats, utc);
            }
        }
    }
//    else if (strstr(s, "RMC") || strstr(s, "GNRMC") || strstr(s, "GPRMC")) {
//        char copy[NMEA_BUF_LEN];
//        strncpy(copy, s, NMEA_BUF_LEN);
//        char *fields[20];
//        int f = 0;
//        char *tok = strtok(copy, ",");
//        while (tok && f < 20) { fields[f++] = tok; tok = strtok(NULL, ","); }
//
//        /* Поля RMC: 1=time,2=status,3=lat,4=N/S,5=lon,6=E/W */
//        if (f > 6 && fields[2] && fields[3] && fields[5]) {
//            if (fields[2][0] == 'A' && fields[3][0] != '\0' && fields[5][0] != '\0') {
//                double lat = nmea_to_deg(fields[3]);
//                double lon = nmea_to_deg(fields[5]);
//                if (fields[4][0] == 'S') lat = -lat;
//                if (fields[6][0] == 'W') lon = -lon;
//                char utc[16] = "---";
//                if (fields[1] && strlen(fields[1]) >= 6) {
//                    snprintf(utc, sizeof(utc), "%.2s:%.2s:%.2s", fields[1], fields[1]+2, fields[1]+4);
//                }
//                show_gps_on_oled(lat, (lat>=0)?'N':'S', lon, (lon>=0)?'E':'W', NAN, -1, utc);
//            }
//        }
//    }
}


#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

/* format_coord: перетворює double -> "DD.dddddd X" або "---" якщо NaN
   decimals: кількість знаків після коми (наприклад 6)
   out_sz повинна бути достатньою (наприклад 32)
*/
static void format_coord(double val, char pos_dir, char neg_dir, char *out, size_t out_sz, int decimals)
{
    if (isnan(val)) {
        strncpy(out, "---", out_sz);
        out[out_sz-1] = '\0';
        return;
    }

    /* уникнути -0.000... */
    if (fabs(val) < 1e-12) val = 0.0;

    double a = fabs(val);

    /* ціла частина підходить в unsigned long (широта/довгота < 360) */
    unsigned long whole = (unsigned long)a;

    /* дробова частина з округленням */
    double fracd = a - (double)whole;
    double mult = 1.0;
    for (int i = 0; i < decimals; ++i) mult *= 10.0;
    unsigned long frac = (unsigned long)(fracd * mult + 0.5);

    /* обробка випадку, коли округлення дробу додає 1 до цілої частини */
    if (frac >= (unsigned long)mult) {
        whole += 1UL;
        frac = 0UL;
    }

    /* побудова рядка дробової частини з ведучими нулями */
    char frac_buf[32];
    if (decimals <= 0) {
        frac_buf[0] = '\0';
    } else {
        frac_buf[decimals] = '\0';
        for (int i = decimals - 1; i >= 0; --i) {
            frac_buf[i] = '0' + (char)(frac % 10UL);
            frac /= 10UL;
        }
    }

    char dir = (val >= 0.0) ? pos_dir : neg_dir;

    if (decimals > 0) {
        /* використовуємо %lu замість %llu */
        snprintf(out, out_sz, "%lu.%s %c", whole, frac_buf, dir);
    } else {
        snprintf(out, out_sz, "%lu %c", whole, dir);
    }
}

/* Виправлена show_gps_on_oled */
static void show_gps_on_oled(double lat, char lat_dir, double lon, char lon_dir, double alt, int sats, const char *utc_time)
{
    char buf[48];
    char line[64];

    ssd1306_clear();
    ssd1306_write_string(0, 2, "GPS DATA:");
    ssd1306_write_string(0, 3, "----------------");

    if (!isnan(lat)) {
        format_coord(lat, 'N', 'S', buf, sizeof(buf), 6);
        snprintf(line, sizeof(line), "Lat: %s", buf);
        ssd1306_write_string(0, 4, line);
    } else {
        ssd1306_write_string(0, 4, "Lat: ---");
    }

    if (!isnan(lon)) {
        format_coord(lon, 'E', 'W', buf, sizeof(buf), 6);
        snprintf(line, sizeof(line), "Lon: %s", buf);
        ssd1306_write_string(0, 5, line);
    } else {
        ssd1306_write_string(0, 5, "Lon: ---");
    }

    if (!isnan(alt)) {
        snprintf(buf, sizeof(buf), "Alt: %ld m", (long)lround(alt));
        ssd1306_write_string(0, 6, buf);
    } else {
        ssd1306_write_string(0, 6, "Alt: ---");
    }

    ssd1306_write_string(0, 7, "----------------");

    char utc_clean[20] = "---";
    if (utc_time) {
        size_t len = strcspn(utc_time, "\r\n");
        if (len >= sizeof(utc_clean)) len = sizeof(utc_clean)-1;
        memcpy(utc_clean, utc_time, len);
        utc_clean[len] = '\0';
    }
    if (sats >= 0) snprintf(line, sizeof(line), "Sats:%2d  Time:%s", sats, utc_clean);
    else snprintf(line, sizeof(line), "Time:%s", utc_clean);
    ssd1306_write_string(0, 0, line);

//    ssd1306_update();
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
