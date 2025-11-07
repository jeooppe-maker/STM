#ifndef E32_H_
#define E32_H_

#include "main.h"
#include <stdint.h>
#include <stddef.h>

void E32_Init(void); /* опціонально: налаштування GPIO/режимів, викликається з main */
HAL_StatusTypeDef E32_SendPayload(const uint8_t *buf, uint16_t len);
uint8_t E32_WaitAux(uint32_t timeout_ms); /* 1 - ready, 0 - timeout */
void E32_RegisterUart(UART_HandleTypeDef *huart);
#endif /* E32_H_ */
