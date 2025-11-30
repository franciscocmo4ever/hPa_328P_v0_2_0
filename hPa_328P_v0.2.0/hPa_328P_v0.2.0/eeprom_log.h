/*
 * eeprom_log.h
 *
 * Created: 30/11/2025 17:38:13
 *  Author: franc
 */ 

#ifndef EEPROM_LOG_H
#define EEPROM_LOG_H

#include <stdint.h>

void eeprom_log_init(void);
void eeprom_logStore(float press_hpa);
void eeprom_getHistory(int *out60);  // 60 valores em décimos de hPa
float eeprom_calcTrend(void);        // tendência simples (diferença média)

#endif
