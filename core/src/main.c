#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#include "adc.h"

#define BAUD 9600UL
#define UBRR_VALUE ((F_CPU / (16UL * BAUD)) - 1)

void UART_Init(void)
{
    UBRR0H = (uint8_t)(UBRR_VALUE >> 8);
    UBRR0L = (uint8_t)UBRR_VALUE;

    UCSR0B = (1 << TXEN0);
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void UART_Transmit(char data)
{
    while (!(UCSR0A & (1 << UDRE0)));

    UDR0 = data;
}

void UART_Print(char *str)
{
    while (*str)
    {
        UART_Transmit(*str++);
    }
}

void UART_PrintNumber(uint16_t num)
{
    char buffer[6];
    uint8_t i = 0;

    if (num == 0)
    {
        UART_Transmit('0');
        return;
    }

    while (num > 0)
    {
        buffer[i++] = (num % 10) + '0';
        num /= 10;
    }

    while (i > 0)
    {
        UART_Transmit(buffer[--i]);
    }
}

int main(void)
{
    ADC_Init();
    UART_Init();

    while (1)
    {
        uint16_t value = ADC_Read(0);

        UART_Print("ADC Value: ");
        UART_PrintNumber(value);
        UART_Print("\r\n");

        _delay_ms(500);
    }
}