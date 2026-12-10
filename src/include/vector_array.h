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

#ifndef VECTOR_ARRAY_H
#define VECTOR_ARRAY_H

/* Include feudc header for types */
#include "../../include/feudc.h"
#include <stdlib.h>

/* String vector type definition */
typedef struct {
  char **items;
  size_t size;
  size_t capacity;
} StringVec;

/* String vector function */
void vec_init(StringVec *v);
int vec_push(StringVec *v, const char *s);
void vec_free(StringVec *v);

#endif // VECTOR_ARRAY_H
