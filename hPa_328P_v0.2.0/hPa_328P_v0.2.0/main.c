/*
 * hPa_328P_v0.2.0.c
 *
 * Created: 30/11/2025 17:30:37
 * Author : franc
 */ 


#define F_CPU 1000000UL

#include <avr/io.h>
#include <util/delay.h>
#include "i2c_master.h"
#include "ssd1306.h"
#include "bmp180.h"
#include "ds1307.h"
#include "eeprom_log.h"




static void tela_status(float press, float temp, rtc_time_t *t)
{
	ssd1306_clear();

	ssd1306_setCursor(0, 0);
	ssd1306_printf("hPa: %.1f", press);

	ssd1306_setCursor(0, 10);
	ssd1306_printf("Temp: %.1fC", temp);

	ssd1306_setCursor(0, 20);
	ssd1306_printf("Hora: %02u:%02u:%02u",
	t->hour, t->min, t->sec);

	float trend = eeprom_calcTrend();
	ssd1306_setCursor(0, 30);
	if (trend > 0.5f)
	ssd1306_print("Tend.: SUBINDO");
	else if (trend < -0.5f)
	ssd1306_print("Tend.: CAINDO");
	else
	ssd1306_print("Tend.: ESTAVEL");

	ssd1306_update();
}

static void tela_grafico(void)
{
	int hist[60];
	eeprom_getHistory(hist);

	uint16_t min = 65535, max = 0;

	for (int i=0;i<60;i++)
	{
		if (hist[i] == 0) continue;
		if (hist[i] < min) min = hist[i];
		if (hist[i] > max) max = hist[i];
	}
	if (max == 0 || min == 100000) return;

	ssd1306_clear();

	for (int x = 0; x < 60; x++)
	{
		int v = hist[x];
		int y = 63 - ( (v - min) * 63 ) / (max - min);
		if (y < 0) y = 0;
		if (y > 63) y = 63;
		ssd1306_drawPixel(x, y, 1);
	}

	ssd1306_update();
}

int main(void)
{
	i2c_init();
	ssd1306_init();
	bmp180_init();
	ds1307_init();
	eeprom_log_init();

	rtc_time_t agora;

	while (1)
	{
		//float press = bmp180_readPressure_hPa();
		//float temp  = bmp180_readTemperature();
		float press = bmp180_getPressure();
		float temp  = bmp180_getTemperature();

		
		ds1307_getTime(&agora);

		// grava um ponto no histórico a cada ~60s (bem simplificado)
		static uint16_t counter = 0;
		if (counter == 0)
		eeprom_logStore(press);
		counter++;
		if (counter > 60000) // número grande só pra não usar timer
		counter = 0;

		tela_status(press, temp, &agora);
		_delay_ms(1500);

		// aqui você pode alternar de tela via botão se quiser
		// por enquanto, só mostra o gráfico de vez em quando
		static uint8_t toggle = 0;
		toggle++;
		if (toggle >= 10)
		{
			tela_grafico();
			_delay_ms(1500);
			toggle = 0;
		}
	}
}
