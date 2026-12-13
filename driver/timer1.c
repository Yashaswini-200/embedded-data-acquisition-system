#include "timer1.h"
#include <avr/io.h>

void Timer1_Init(void)
{
    TCCR1A = 0x00;
    TCCR1B = (1 << WGM12);  

    OCR1A = 2499;

    TIMSK1 &= ~(1 << OCIE1A); 
}

void Timer1_Start(void)
{
    TCNT1 = 0;

    TIFR1 = (1 << OCF1A); 
    TIMSK1 |= (1 << OCIE1A);

    TCCR1B = (TCCR1B & ~((1 << CS12) | (1 << CS11) | (1 << CS10)))| (1 << CS11) | (1 << CS10); 
}

void Timer1_Stop(void)
{
    TCCR1B &= ~((1 << CS12) | (1 << CS11) | (1 << CS10));
    TIMSK1 &= ~(1 << OCIE1A);
}