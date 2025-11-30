/*
 * i2c_master.h
 *
 * Created: 30/11/2025 17:31:23
 *  Author: franc
 */ 


#ifndef I2C_MASTER_H
#define I2C_MASTER_H

#include <avr/io.h>
#include <stdint.h>

// Inicializa TWI em ~100kHz com F_CPU = 1MHz
void i2c_init(void);

// Condição START
void i2c_start(void);

// Condição STOP
void i2c_stop(void);

// Envia 1 byte, retorna status TWSR & 0xF8
uint8_t i2c_write(uint8_t data);

// Lê 1 byte com ACK
uint8_t i2c_read_ack(void);

// Lê 1 byte com NACK
uint8_t i2c_read_nack(void);

#endif
