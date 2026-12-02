#include "../../driver/gpio.h"

int main (void)
{   
    GPIO_PinMode(&DDRB,5,GPIO_OUTPUT);
    GPIO_write(&PORTB,5,GPIO_HIGH);
    while(1){
        Toggle_GPIO_pin(&PORTB,5);
    }
    
}
