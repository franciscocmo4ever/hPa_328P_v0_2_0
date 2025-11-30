/*
 * bmp180.h
 *
 * Created: 30/11/2025 17:36:39
 *  Author: franc
 */ 


#ifndef BMP180_H
#define BMP180_H

#include <stdint.h>

#define BMP180_ADDR  0x77   // Endereço I2C do BMP180

void bmp180_init(void);
float bmp180_getTemperature(void);
float bmp180_getPressure(void);

#endif
