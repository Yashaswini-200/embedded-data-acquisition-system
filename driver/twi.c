#include "twi.h"
#include <avr/io.h>

#define F_CPU 16000000UL
#define SCL_FREQ 100000UL

#define TWI_STATUS (TWSR & 0xF8)
#define TWI_TIMEOUT 60000U

#define START_TRANSMITTED       0x08
#define REP_START_TRANSMITTED   0x10
#define SLA_W_ACK               0x18
#define DATA_W_ACK              0x28
#define SLA_R_ACK               0x40
#define DATA_R_ACK              0x50
#define DATA_R_NACK             0x58

static uint8_t TWI_Wait(void)
{
    uint16_t timeout = TWI_TIMEOUT;

    while (!(TWCR & (1 << TWINT)))
    {
        if (--timeout == 0)
            return 0;
    }

    return 1;
}

void TWI_init(void)
{
    // Prescaler = 1
    TWSR &= ~((1 << TWPS1) | (1 << TWPS0));

    // Configure SCL frequency
    TWBR = (uint8_t)((F_CPU / SCL_FREQ - 16UL) / 2UL);

    // Enable TWI
    TWCR = (1 << TWEN);
}

uint8_t TWI_start(void)
{
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);

    if (!TWI_Wait())
        return 0xFF;

    uint8_t status = TWI_STATUS;

    if (status == START_TRANSMITTED ||
        status == REP_START_TRANSMITTED)
        return status;

    return status;
}

void TWI_stop(void)
{
    TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);

    while (TWCR & (1 << TWSTO));
}

uint8_t TWI_write(uint8_t address, uint8_t data)
{
    if (address > 0x7F)
        return 0xFF;

    // Send SLA + W
    TWDR = (address << 1);

    TWCR = (1 << TWINT) | (1 << TWEN);

    if (!TWI_Wait())
        return 0xFF;

    uint8_t status = TWI_STATUS;

    if (status != SLA_W_ACK)
        return status;

    // Send data byte
    TWDR = data;

    TWCR = (1 << TWINT) | (1 << TWEN);

    if (!TWI_Wait())
        return 0xFF;

    return TWI_STATUS;
}

uint8_t TWI_read(uint8_t address, uint8_t ack, uint8_t *data)
{
    if (address > 0x7F || data == 0)
        return 0xFF;

    // Send SLA + R
    TWDR = (address << 1) | 1;

    TWCR = (1 << TWINT) | (1 << TWEN);

    if (!TWI_Wait())
        return 0xFF;

    if (TWI_STATUS != SLA_R_ACK)
        return TWI_STATUS;

    // Receive data with ACK or NACK
    if (ack)
        TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWEA);
    else
        TWCR = (1 << TWINT) | (1 << TWEN);

    if (!TWI_Wait())
        return 0xFF;

    uint8_t status = TWI_STATUS;

    if (ack && status != DATA_R_ACK)
        return status;

    if (!ack && status != DATA_R_NACK)
        return status;

    *data = TWDR;

    return status;
}