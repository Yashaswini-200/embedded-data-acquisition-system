#include "gpio.h"

void GPIO_PinMode(volatile uint8_t *ddr , uint8_t pin , GPIO_direction direction){
    if(ddr==0 || pin > 7) return;
    if(direction == GPIO_OUTPUT){
        *ddr|= (uint8_t)(1U<<pin);
    }
    else if (direction == GPIO_INPUT){
        *ddr&= ~(uint8_t)(1U<<pin);
    }
}
void GPIO_write(volatile uint8_t *port , uint8_t pin , GPIO_state state){
    if(port == 0 || pin > 7) return;
    if(state == GPIO_HIGH){
        *port|= (uint8_t)(1U<<pin);
    }
    else if (state == GPIO_LOW){
        *port&= ~(uint8_t)(1U<<pin);
    }
}

void Toggle_GPIO_pin(volatile uint8_t *pin_reg,uint8_t pin)
{
    if (pin_reg == 0 || pin > 7)
        return;

    *pin_reg = (uint8_t)(1U << pin);
}
GPIO_state GPIO_read(volatile uint8_t *p_in, uint8_t pin){
    if(pin>7) return 0;
    return ((*p_in & (1U<<pin))>>pin);
}

