#ifndef GPIO_H
#define GPIO_H

#include <avr/io.h>
#include <stdint.h>
typedef enum{
    GPIO_OUTPUT=1,
    GPIO_INPUT=0
}GPIO_direction;

typedef enum{
    GPIO_HIGH=1,
    GPIO_LOW=0
}GPIO_state;

void GPIO_PinMode(volatile uint8_t *ddr , uint8_t pin ,  GPIO_direction direction);

void GPIO_write(volatile uint8_t *port , uint8_t pin , GPIO_state state);

void Toggle_GPIO_pin(volatile uint8_t *port , uint8_t pin);

GPIO_state GPIO_read(volatile uint8_t *p_in , uint8_t pin);

#endif
