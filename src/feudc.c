#include "../include/feudc.h"
#include <stdio.h>

void handle_catch_flags(char *flag, void (*function)(void)) {
  if (function != NULL) {
    function();
  }

  return;
}
void handle_catch_options() { return; }

feudc_type feudc = {
    .flags = NULL,
    .options = NULL,
    .catch_flags = handle_catch_flags,
    .catch_options = handle_catch_options,
};
