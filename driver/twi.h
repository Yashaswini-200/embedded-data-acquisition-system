#ifndef TWI_H
#define TWI_H

#include <stdint.h>

void TWI_init(void);
uint8_t TWI_start(void);
void TWI_stop(void);
uint8_t TWI_write(uint8_t address, uint8_t data);
uint8_t TWI_read(uint8_t address, uint8_t ack, uint8_t *data);

#endif