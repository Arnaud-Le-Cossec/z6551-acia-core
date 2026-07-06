/*                       
     _____ ___ ___ ___  __ 
    |__   |  _|  _|  _|/  |     Z6551 ACIA Emulator - Console utility
    |   __| . |_  |_  | | |     Copyright (C) 2026 - Arnaud LE COSSEC
    |_____|___|___|___| |_|     version 1.0.0
                       
    This program is free software; you can redistribute it and/or modify
    it under the terms of the MIT License.
    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    MIT License for more details.    
*/

#ifndef Z6551_CONSOLE_H_INCLUDED
#define Z6551_CONSOLE_H_INCLUDED

#include <stdio.h>

#if defined(_WIN32) || defined(_WIN64)
#include <conio.h>
#else

#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

/**
 * @brief Check if a key was pressed (Non-blocking)
 * @returns 1 if a key was pressed, 0 otherwise
 */
int kbhit(void);

#endif // Z6551_CONSOLE_PLATFORM

#endif // Z6551_CONSOLE_H_INCLUDED