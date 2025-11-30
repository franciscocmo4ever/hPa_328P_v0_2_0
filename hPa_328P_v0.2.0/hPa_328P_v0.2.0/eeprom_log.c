/*
 * eeprom_log.c
 *
 * Created: 30/11/2025 17:38:24
 *  Author: franc
 */ 



#include "eeprom_log.h"
#include <avr/eeprom.h>

#define LOG_SIZE 60

// layout na EEPROM:
// addr 0..1 : índice atual (uint16_t)
// addr 2..3 : reservado
// addr 4..  : LOG_SIZE * uint16_t (pressão *10)

static uint16_t EEMEM ee_index;
static uint16_t EEMEM ee_data[LOG_SIZE];

static uint16_t ram_index;

void eeprom_log_init(void)
{
	ram_index = eeprom_read_word(&ee_index);
	if (ram_index >= LOG_SIZE)
	ram_index = 0;
}

void eeprom_logStore(float press_hpa)
{
	uint16_t val = (uint16_t)(press_hpa * 10.0f); // ex: 1013.2 -> 10132

	eeprom_write_word(&ee_data[ram_index], val);

	ram_index++;
	if (ram_index >= LOG_SIZE)
	ram_index = 0;

	eeprom_write_word(&ee_index, ram_index);
}

void eeprom_getHistory(int *out60)
{
	for (uint16_t i = 0; i < LOG_SIZE; i++)
	{
		uint16_t idx = (ram_index + i) % LOG_SIZE;
		uint16_t v = eeprom_read_word(&ee_data[idx]);
		out60[i] = (int)v;
	}
}

float eeprom_calcTrend(void)
{
	// comparação entre média da metade mais antiga e metade mais recente
	int hist[LOG_SIZE];
	eeprom_getHistory(hist);

	int32_t old_sum = 0;
	int32_t new_sum = 0;

	for (int i=0;i<LOG_SIZE/2;i++)
	old_sum += hist[i];

	for (int i=LOG_SIZE/2;i<LOG_SIZE;i++)
	new_sum += hist[i];

	float old_avg = old_sum / (LOG_SIZE/2) / 10.0f;
	float new_avg = new_sum / (LOG_SIZE/2) / 10.0f;

	return new_avg - old_avg; // hPa
}
