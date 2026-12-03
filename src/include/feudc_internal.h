#ifndef FEUDC_INTERNAL_H
#define FEUDC_INTERNAL_H

#include "../../include/feudc.h"

int compare(char *origin, char *check_against);
int check_array(char **array, int count_max);
int find(char *origin, char *in_string);

int handle_catch_flags(feudc_flag target_flag);
int handle_catch_options(feudc_options target_options);

extern int captured_argc;
extern char **captured_argv;

#endif // FEUDC_INTERNAL_H
