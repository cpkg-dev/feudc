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

#include "include/vector_array.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void vec_init(StringVec *v) {
  v->items = NULL;
  v->size = 0;
  v->capacity = 0;
}

int vec_push(StringVec *v, const char *s) {
  if (v->size == v->capacity) {
    size_t new_cap = (v->capacity == 0) ? 4 : v->capacity * 2;
    char **tmp = realloc(v->items, new_cap * sizeof *tmp);
    if (!tmp) {
      return -1;
    }
    v->items = tmp;
    v->capacity = new_cap;
  }

  char *copy = malloc(strlen(s) + 1);
  if (!copy) {
    return -1;
  }
  strcpy(copy, s);

  v->items[v->size++] = copy;
  // copy[strlen(s)] = '0';
  return 0;
}

void vec_free(StringVec *v) {
  for (size_t i = 0; i < v->size; i++) {
    free(v->items[i]);
  }
  free(v->items);
  v->items = NULL;
  v->size = 0;
  v->capacity = 0;
}
