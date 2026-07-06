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

#include "z6551.h"
#include "console.h"

//*****************************************************************************
// Private functions
//*****************************************************************************

void _z6551_soft_reset(z6551_acia_t* acia_s) {
    /*clear command register*/
    acia_s->reg.command.data_terminal_ready_flag = 0;
    acia_s->reg.command.rx_irq_enable_flag = 0;
    acia_s->reg.command.tx_controls = 0;
    acia_s->reg.command.echo_mode_flag = 0;

    /*clear status register*/
    acia_s->reg.status.overrun_error_flag = 0;
}

//*****************************************************************************
// Public functions
//*****************************************************************************

void z6551_init(z6551_acia_t* acia_s){
    /*placeholder*/
    return;
}

void z6551_reset(z6551_acia_t* acia_s) {
    /*clear control register*/
    acia_s->reg.control.baudrate = 0;
    acia_s->reg.control.clock_source = 0;
    acia_s->reg.control.word_length = 0;
    acia_s->reg.control.stop_bits = 0;

    /*clear command register*/
    acia_s->reg.command.data_terminal_ready_flag = 0;
    acia_s->reg.command.rx_irq_enable_flag = 0;
    acia_s->reg.command.tx_controls = 0;
    acia_s->reg.command.echo_mode_flag = 0;
    acia_s->reg.command.parity_check_controls = 0;

    /*clear status register*/
    acia_s->reg.status.parity_error_flag = 0;
    acia_s->reg.status.framing_error_flag = 0;
    acia_s->reg.status.overrun_error_flag = 0;
    acia_s->reg.status.rx_full_flag = 0;
    acia_s->reg.status.tx_empty_flag = 1;
    acia_s->reg.status.dcd_flag = 0;
    acia_s->reg.status.dsr_flag = 0;
    acia_s->reg.status.irq_flag = 0;

    acia_s->reg.tx = 0U;
    acia_s->reg.rx = 0U;
}

uint8_t z6551_read(z6551_acia_t* acia_s, z6551_register_select_t register_select){
    switch (register_select)
    {
        case TX_RX:
            /* Access RX register */
            acia_s->reg.status.rx_full_flag = 0;
            return acia_s->reg.rx;
        case RST_STA:
            /* Read Status register*/
            return  (uint8_t)(
                acia_s->reg.status.parity_error_flag |
                acia_s->reg.status.framing_error_flag << 1 |
                acia_s->reg.status.overrun_error_flag << 2 |
                acia_s->reg.status.rx_full_flag << 3 |
                acia_s->reg.status.tx_empty_flag << 4 |
                acia_s->reg.status.dcd_flag << 5 |
                acia_s->reg.status.dsr_flag << 6 |
                acia_s->reg.status.irq_flag << 7
            );
        case CMD:
            /* Read Command register*/
            return (uint8_t)(
                acia_s->reg.command.data_terminal_ready_flag |
                acia_s->reg.command.rx_irq_enable_flag << 1 |
                acia_s->reg.command.tx_controls << 2 |
                acia_s->reg.command.echo_mode_flag << 4 |
                acia_s->reg.command.parity_check_controls << 5
            );
        case CTL:
            /* Read Control register*/
            return (uint8_t)(
                acia_s->reg.control.baudrate |
                acia_s->reg.control.clock_source << 4 |
                acia_s->reg.control.word_length << 5 |
                acia_s->reg.control.stop_bits << 7
            );
        default:
            return 0;
    }
}

void z6551_write(z6551_acia_t* acia_s, z6551_register_select_t register_select, uint8_t val){
    switch (register_select)
    {
        case TX_RX:
            /* Access TX RX registers */
            acia_s->reg.tx = val;
            acia_s->reg.status.tx_empty_flag = 0;
            break;
        case RST_STA:
            /* Write to status register = Soft reset*/
            _z6551_soft_reset(acia_s);
            break;
        case CMD:
            /* Write to command register */
            acia_s->reg.command.data_terminal_ready_flag = val & 0b1;
            acia_s->reg.command.rx_irq_enable_flag = (val >> 1) & 0b1;
            acia_s->reg.command.tx_controls = (val >> 2) & 0b11;
            acia_s->reg.command.echo_mode_flag = (val >> 4) & 0b1;
            acia_s->reg.command.parity_check_controls = (val >> 5) & 0b111;
            break;
        case CTL:
            /* Write to control register */
            acia_s->reg.control.baudrate = val & 0b1111;
            acia_s->reg.control.clock_source = (val >> 4) & 0b1;
            acia_s->reg.control.word_length = (val >> 5) & 0b11;
            acia_s->reg.control.stop_bits = (val >> 7) & 0b1;
            break;
        default:
            break;
    }
}

int z6551_step(z6551_acia_t* acia_s) {

    /* Process TX */
    if(acia_s->reg.tx != 0){
        printf("%c", (char)acia_s->reg.tx);
        acia_s->reg.tx = 0;
        acia_s->reg.status.tx_empty_flag = 1;
    }

    /* Process RX */
    if (kbhit()) {
        char ch = getchar();
        acia_s->reg.rx = ch;
        acia_s->reg.status.rx_full_flag = 1;
    }

    return 1;
}
