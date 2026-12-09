#include "../include/feudc.h"
#include "include/internal.h"

// OLD CODE< NOT WORKING
int run_function(feudc_callback_t ex, char *args[]) {
  switch (ex.function_type) {
  case none_func:
    return 0;
  case void_func:
    if (ex.function.void_function)
      ex.function.void_function();
    return 0;
  case int_func:
    return ex.function.int_function ? ex.function.int_function() : 0;
  case void_args_func:
    if (ex.function.void_args_function)
      ex.function.void_args_function(args);
    return 0;
  case int_args_func:
    return ex.function.int_args_function ? ex.function.int_args_function(args)
                                         : 0;
  }
  return 0;
}
