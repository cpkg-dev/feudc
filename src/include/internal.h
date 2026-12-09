/*
 * feudc a argument parser for C
 * Copyright (C) 2026 cpkg-team

 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.

 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.

 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef FEUDC_INTERNAL_H
#define FEUDC_INTERNAL_H

#include "../../include/feudc.h"

// Global argc and argv values
extern int captured_argc;
extern char **captured_argv;

// Helpers
int compare(char *origin, char *check_against);
int check_array(char **array, int count_max);
int find(char *origin, char *in_string);

// Type definitions
// typedef struct {
// union {
// void(*void_function);
// int int_function;
// } function;
// func_t function_type;
// } feudc_callback_t;

#endif // FEUDC_INTERNAL_H
