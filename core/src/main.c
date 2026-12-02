#include "../../driver/gpio.h"

int main(void)
{
    GPIO_PinMode(&DDRD, 5, GPIO_OUTPUT);

    while (1)
    {
        Toggle_GPIO_pin(&PIND, 5);

        for (volatile uint32_t i = 0; i < 50000UL; i++)
        {
            // Busy-wait; approximate pause, not precise timing
        }
    }
}