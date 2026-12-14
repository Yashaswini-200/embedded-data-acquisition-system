#ifndef UART_H
#define UART_H
#include <stdint.h>

void UART_Init(void);
void UART_Transmit(uint8_t data);
uint8_t UART_Receive(void);
void UART_print(const char *str);

#endif 