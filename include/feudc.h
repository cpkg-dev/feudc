#ifndef FEUD_H
#define FEUD_H

typedef struct feudc_type {
  // set
  char **flags;   // Set flags for feudc to look out for
  char **options; // Set options for feudc to look out for

  // catch
  void (*catch_flags)(char *flag, // Catch a flag specifed in feudc.flags
                      void (*function)(void)); // execute a function

  void (*catch_options)(); // Catch an option specified in feudc.options and
                           // execute a function
} feudc_type;

extern feudc_type feudc;

#endif // FEUD_H
