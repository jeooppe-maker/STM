#include "e32.h"
#include <string.h>

/* Використовувати той же huart1, що створюється CubeMX */

static UART_HandleTypeDef *e32_huart = NULL;

void E32_RegisterUart(UART_HandleTypeDef *huart)
{
  e32_huart = huart;
}
/* Якщо пiни визначені в main.h або в CubeMX — використовуємо їх.
   Інакше можна визначити тут свої константи під пiни */
#ifndef E32_M0_GPIO_Port
#define E32_M0_GPIO_Port GPIOA
#define E32_M0_Pin       GPIO_PIN_0
#endif

#ifndef E32_M1_GPIO_Port
#define E32_M1_GPIO_Port GPIOA
#define E32_M1_Pin       GPIO_PIN_1
#endif

#ifndef E32_AUX_GPIO_Port
#define E32_AUX_GPIO_Port GPIOA
#define E32_AUX_Pin       GPIO_PIN_2
#endif

void E32_Init(void)
{
  /* Якщо M0/M1 фізично на GND — ця функція може бути порожньою.
     Якщо вони підключені до MCU — встановимо в 0 для прозорого режиму */
//  HAL_GPIO_WritePin(E32_M0_GPIO_Port, E32_M0_Pin, GPIO_PIN_RESET);
//  HAL_GPIO_WritePin(E32_M1_GPIO_Port, E32_M1_Pin, GPIO_PIN_RESET);
  HAL_Delay(50);
}

uint8_t E32_WaitAux(uint32_t timeout_ms)
{
  uint32_t start = HAL_GetTick();
  /* Якщо AUX не підключений до MCU — можна повертати 1 одразу */
//  while (HAL_GPIO_ReadPin(E32_AUX_GPIO_Port, E32_AUX_Pin) == GPIO_PIN_RESET)
//  {
//    if ((HAL_GetTick() - start) >= timeout_ms) return 0;
//    HAL_Delay(1);
//  }
  return 1;
}

//HAL_StatusTypeDef E32_SendPayload(const uint8_t *buf, uint16_t len)
//{
//  /* Переконаємось, що модуль готовий (опціонально) */
//  E32_WaitAux(200);
//
//  return HAL_UART_Transmit(&huart3, (uint8_t*)buf, len, 2000);
//}

HAL_StatusTypeDef E32_SendPayload(const uint8_t *buf, uint16_t len)
{
  if (e32_huart == NULL) return HAL_ERROR;
  E32_WaitAux(200);
  return HAL_UART_Transmit(e32_huart, (uint8_t*)buf, len, 2000);
}
//HAL_StatusTypeDef E32_SendPayload(const uint8_t *buf, uint16_t len)
//{
//  if (e32_huart == NULL) return HAL_ERROR;
//
//  // Чекати готовності модулю перед передачею
//  if (E32_WaitAux(1000) != HAL_OK) return HAL_ERROR; // довше таймаут
//
//  // Переконайтесь, що len > 0
//  if (len == 0) return HAL_ERROR;
//
//  // Відправка по UART (блокує до завершення відправки байтів по UART)
//  if (HAL_UART_Transmit(e32_huart, (uint8_t*)buf, len, 2000) != HAL_OK) {
//    return HAL_ERROR;
//  }
//
//  // Після відправки байтів UART модуль почне RF передачу — потрібно почекати поки AUX стане HIGH
//  if (E32_WaitAux(5000) != HAL_OK) {
//    // таймаут — можливо модуль завис або передача не стартувала
//    return HAL_ERROR;
//  }
//
//  return HAL_OK;
//}
