/*
 * i2c_master.c
 *
 * Created: 30/11/2025 17:31:57
 *  Author: franc
 */ 


#include "i2c_master.h"
#include <util/twi.h>

void i2c_init(void)
{
	// Prescaler = 1
	TWSR = 0x00;
	// TWBR calculado para ~100kHz em F_CPU = 1MHz
	// f_SCL = F_CPU / (16 + 2*TWBR*presc)
	// 100k = 1M / (16 + 2*TWBR)  -> TWBR ? 32
	TWBR = 32;
	// Habilita TWI
	TWCR = (1<<TWEN);
}

void i2c_start(void)
{
	TWCR = (1<<TWINT)|(1<<TWSTA)|(1<<TWEN);
	while (!(TWCR & (1<<TWINT)));
}

void i2c_stop(void)
{
	TWCR = (1<<TWINT)|(1<<TWSTO)|(1<<TWEN);
}

uint8_t i2c_write(uint8_t data)
{
	TWDR = data;
	TWCR = (1<<TWINT)|(1<<TWEN);
	while (!(TWCR & (1<<TWINT)));
	return (TWSR & 0xF8);
}

uint8_t i2c_read_ack(void)
{
	TWCR = (1<<TWINT)|(1<<TWEN)|(1<<TWEA);
	while (!(TWCR & (1<<TWINT)));
	return TWDR;
}

uint8_t i2c_read_nack(void)
{
	TWCR = (1<<TWINT)|(1<<TWEN);
	while (!(TWCR & (1<<TWINT)));
	return TWDR;
}
