#ifndef FEUDC_INTERNAL_H
#define FEUDC_INTERNAL_H

int compare(char *origin, char *check_against);

int check_array(char **array, int count_max);

int find(char *origin, char *in_string);

extern int captured_argc;
extern char **captured_argv;

#endif // FEUDC_INTERNAL_H
