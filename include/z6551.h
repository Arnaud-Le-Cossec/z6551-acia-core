/*                       
     _____ ___ ___ ___  __ 
    |__   |  _|  _|  _|/  |     Z6551 ACIA Emulator
    |   __| . |_  |_  | | |     Copyright (C) 2026 - Arnaud LE COSSEC
    |_____|___|___|___| |_|     version 1.0.0
                       
    This program is free software; you can redistribute it and/or modify
    it under the terms of the MIT License.
    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    MIT License for more details.    
*/

#ifndef Z6551_CORE_H_INCLUDED
#define Z6551_CORE_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

#define FALSE 0U
#define TRUE 1U

typedef enum {
    TX_RX   = 0b00,
    RST_STA = 0b01,
    CMD     = 0b10,
    CTL     = 0b11
} z6551_register_select_t;

typedef enum {
    WRITE   = 0,
    READ    = 1
} z6551_read_write_t;

/*Status register structure*/
typedef struct
{
    uint8_t parity_error_flag;
    uint8_t framing_error_flag;
    uint8_t overrun_error_flag;
    uint8_t rx_full_flag;
    uint8_t tx_empty_flag;
    uint8_t dcd_flag;
    uint8_t dsr_flag;
    uint8_t irq_flag;
} z6551_status_register_t;

/*Control register structure*/
typedef struct
{
    uint8_t baudrate;
    uint8_t clock_source;
    uint8_t word_length;
    uint8_t stop_bits;
} z6551_control_register_t;

/*Command register structure*/
typedef struct
{
    uint8_t data_terminal_ready_flag;
    uint8_t rx_irq_enable_flag;
    uint8_t tx_controls;
    uint8_t echo_mode_flag;
    uint8_t parity_check_controls;
} z6551_command_register_t;

/*Register set structure*/
typedef struct
{
    z6551_control_register_t control;
    z6551_command_register_t command;
    z6551_status_register_t status;
    uint8_t tx;
    uint8_t rx;
} z6551_register_set_t;

/*IO structure*/
typedef struct
{
    uint8_t databus;
    z6551_register_select_t register_select;
    z6551_read_write_t read_write_flag;
    uint8_t chip_select_flag;
    uint8_t reset_flag;
} z6551_io_t;

/*ACIA structure*/
typedef struct
{
    /*Registers*/
    z6551_register_set_t reg;

    /*IO*/
    //z6551_io_t io;
    
    /*Memory*/
    //uint8_t* memory_ptr;

} z6551_acia_t;


static const int z6551_bandrate_lookup[] = {
    0,      /* 0000 */    
    50,     /* 0001 */
    75,     /* 0010 */
    110,    /* 0011 */
    135,    /* 0100 */    
    150,    /* 0101 */
    300,    /* 0110 */
    600,    /* 0111 */
    1200,   /* 1000 */
    1800,   /* 1001 */
    2400,   /* 1010 */
    3600,   /* 1011 */
    4800,   /* 1100 */
    7200,   /* 1101 */
    9600,   /* 1110 */
    19200,  /* 1111 */
};


/*ACIA workers prototypes*/

/**
 * @brief Init ACIA (placeholder)
 * @param acia_s ACIA structure pointer
 */
void z6551_init(z6551_acia_t* acia_s);

/**
 * @brief Reset ACIA registers
 * @param acia_s ACIA structure pointer
 */
void z6551_reset(z6551_acia_t* acia_s);

/**
 * @brief read from acia's registers
 * @param acia_s ACIA structure pointer
 * @param register_select register select (0-3)
 * @returns register content
 */
uint8_t z6551_read(z6551_acia_t* acia_s, z6551_register_select_t register_select);

/**
 * @brief write into acia's registers
 * @param acia_s ACIA structure pointer
 * @param register_select register select (0-3)
 * @param val value to write
 */
void z6551_write(z6551_acia_t* acia_s, z6551_register_select_t register_select, uint8_t val);


/**
 * @brief execute one instruction from memory at program counter
 * @param acia_s ACIA structure pointer
 * @returns number of clock cycles spent
 */
int z6551_step(z6551_acia_t* acia_s);

#endif // Z6551_CORE_H_INCLUDED