#include "uart.h"
#include <avr/io.h>
#define F_CPU 16000000UL
#define baud 9600
#define UBRR_VAL ((F_CPU / (16UL * baud)) - 1)
void UART_Init(void) {
    UBRR0H = (uint8_t)(UBRR_VAL >> 8);
    UBRR0L = (uint8_t)UBRR_VAL;
    UCSR0A = 0;
    UCSR0B = (1 << RXEN0) | (1 << TXEN0);
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void UART_Transmit(uint8_t data) {
    while (!(UCSR0A & (1 << UDRE0))) ;
    UDR0 = data;  
}

uint8_t UART_Receive(void) {
    while (!(UCSR0A & (1 << RXC0))) ;
    return UDR0;
}

void UART_print(const char *str) {
    while (*str) {
        UART_Transmit((uint8_t)(*str));
        str++;
    }
}