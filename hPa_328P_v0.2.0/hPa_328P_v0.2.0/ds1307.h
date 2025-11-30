/*
 * ds1307.h
 *
 * Created: 30/11/2025 17:34:44
 *  Author: franc
 */ 

#ifndef DS1307_H
#define DS1307_H

#include <stdint.h>

#define DS1307_I2C_ADDR  0x68

typedef struct {
	uint8_t sec;
	uint8_t min;
	uint8_t hour;
	uint8_t day;
	uint8_t date;
	uint8_t month;
	uint8_t year; // 0-99
} rtc_time_t;

void ds1307_init(void);
void ds1307_getTime(rtc_time_t *t);
void ds1307_setTime(const rtc_time_t *t);

#endif
