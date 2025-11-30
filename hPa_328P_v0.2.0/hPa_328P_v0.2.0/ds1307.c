/*
 * ds1307.c
 *
 * Created: 30/11/2025 17:34:55
 *  Author: franc
 */ 


#include "ds1307.h"
#include "i2c_master.h"

static uint8_t bcd2dec(uint8_t v){ return (v>>4)*10 + (v & 0x0F); }
static uint8_t dec2bcd(uint8_t v){ return ((v/10)<<4) | (v%10); }

void ds1307_init(void)
{
	// Garante que CH (bit7 de segundos) esteja 0 (oscilador ligado)
	i2c_start();
	i2c_write((DS1307_I2C_ADDR<<1) | 0);
	i2c_write(0x00); // reg segundos
	i2c_start();
	i2c_write((DS1307_I2C_ADDR<<1) | 1);
	uint8_t sec = i2c_read_nack();
	i2c_stop();

	sec &= 0x7F;

	i2c_start();
	i2c_write((DS1307_I2C_ADDR<<1) | 0);
	i2c_write(0x00);
	i2c_write(sec);
	i2c_stop();
}

void ds1307_getTime(rtc_time_t *t)
{
	i2c_start();
	i2c_write((DS1307_I2C_ADDR<<1) | 0);
	i2c_write(0x00);
	i2c_start();
	i2c_write((DS1307_I2C_ADDR<<1) | 1);
	t->sec   = bcd2dec(i2c_read_ack() & 0x7F);
	t->min   = bcd2dec(i2c_read_ack());
	t->hour  = bcd2dec(i2c_read_ack() & 0x3F);
	t->day   = bcd2dec(i2c_read_ack());
	t->date  = bcd2dec(i2c_read_ack());
	t->month = bcd2dec(i2c_read_ack());
	t->year  = bcd2dec(i2c_read_nack());
	i2c_stop();
}

void ds1307_setTime(const rtc_time_t *t)
{
	i2c_start();
	i2c_write((DS1307_I2C_ADDR<<1) | 0);
	i2c_write(0x00);
	i2c_write(dec2bcd(t->sec   & 0x7F));
	i2c_write(dec2bcd(t->min));
	i2c_write(dec2bcd(t->hour));
	i2c_write(dec2bcd(t->day));
	i2c_write(dec2bcd(t->date));
	i2c_write(dec2bcd(t->month));
	i2c_write(dec2bcd(t->year));
	i2c_stop();
}
