/*
 * bmp180.c
 *
 * Created: 30/11/2025 17:36:49
 *  Author: franc
 */ 

#include "bmp180.h"
#include "i2c_master.h"
#include <util/delay.h>

static int16_t AC1, AC2, AC3;
static uint16_t AC4, AC5, AC6;
static int16_t B1, B2, MB, MC, MD;

static int32_t B5;

// ---- Funções de leitura ----

static uint8_t bmp180_read8(uint8_t reg)
{
	i2c_start();
	i2c_write((BMP180_ADDR << 1) | 0);
	i2c_write(reg);
	i2c_start();
	i2c_write((BMP180_ADDR << 1) | 1);
	uint8_t v = i2c_read_nack();
	i2c_stop();
	return v;
}

static uint16_t bmp180_read16(uint8_t reg)
{
	i2c_start();
	i2c_write((BMP180_ADDR << 1) | 0);
	i2c_write(reg);
	i2c_start();
	i2c_write((BMP180_ADDR << 1) | 1);
	uint8_t msb = i2c_read_ack();
	uint8_t lsb = i2c_read_nack();
	i2c_stop();
	return (msb << 8) | lsb;
}

static void bmp180_write8(uint8_t reg, uint8_t value)
{
	i2c_start();
	i2c_write((BMP180_ADDR << 1) | 0);
	i2c_write(reg);
	i2c_write(value);
	i2c_stop();
}

// ---- Inicialização ----

void bmp180_init(void)
{
	// Ler constantes de calibração
	AC1 = bmp180_read16(0xAA);
	AC2 = bmp180_read16(0xAC);
	AC3 = bmp180_read16(0xAE);
	AC4 = bmp180_read16(0xB0);
	AC5 = bmp180_read16(0xB2);
	AC6 = bmp180_read16(0xB4);
	B1  = bmp180_read16(0xB6);
	B2  = bmp180_read16(0xB8);
	MB  = bmp180_read16(0xBA);
	MC  = bmp180_read16(0xBC);
	MD  = bmp180_read16(0xBE);
}

// ---- Temperatura ----

float bmp180_getTemperature(void)
{
	// Conversão de temperatura
	bmp180_write8(0xF4, 0x2E);
	_delay_ms(5);

	uint16_t UT = bmp180_read16(0xF6);

	int32_t X1 = ((UT - AC6) * AC5) >> 15;
	int32_t X2 = ((int32_t)MC << 11) / (X1 + MD);
	B5 = X1 + X2;

	float temp = (B5 + 8) >> 4;
	temp /= 10.0f;

	return temp;
}

// ---- Pressão em hPa ----

float bmp180_getPressure(void)
{
	// Garantir que temperatura esteja atualizada
	bmp180_getTemperature();

	// Solicitar pressão (OSS = 0)
	bmp180_write8(0xF4, 0x34);
	_delay_ms(8);

	uint32_t UP = bmp180_read16(0xF6);

	int32_t B6 = B5 - 4000;
	int32_t X1 = (B2 * (B6 * B6 >> 12)) >> 11;
	int32_t X2 = (AC2 * B6) >> 11;
	int32_t X3 = X1 + X2;

	int32_t B3 = (((((int32_t)AC1) * 4 + X3) << 0) + 2) >> 2;

	X1 = (AC3 * B6) >> 13;
	X2 = (B1 * (B6 * B6 >> 12)) >> 16;
	X3 = ((X1 + X2) + 2) >> 2;

	uint32_t B4 = (AC4 * (uint32_t)(X3 + 32768)) >> 15;

	uint32_t B7 = ((uint32_t)UP - B3) * (50000 >> 0);

	int32_t p;
	if (B7 < 0x80000000)
	p = (B7 << 1) / B4;
	else
	p = (B7 / B4) << 1;

	X1 = (p >> 8) * (p >> 8);
	X1 = (X1 * 3038) >> 16;

	X2 = (-7357 * p) >> 16;

	p = p + ((X1 + X2 + 3791) >> 4);

	return p / 100.0f;  // hPa
}
