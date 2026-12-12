#include "adc.h"
#include <avr/io.h>
#define Max_Channel 5
#define error 0xFFFF
void ADC_Init(void){
    ADMUX = (1<<REFS0);
    ADCSRA = (1<<ADEN)|(1<<ADPS0) | (1<<ADPS1) | (1<<ADPS2);
}
uint16_t ADC_Read(uint8_t channel){
    if(channel> Max_Channel) return error;
    ADMUX= (ADMUX & ~(0x0F)) | channel ;
    ADCSRA |= (1<<ADSC);
    while(ADCSRA & (1<<ADSC));
    return ADC;
}