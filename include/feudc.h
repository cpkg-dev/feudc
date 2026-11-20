#ifndef FEUDC_H
#define FEUDC_H

typedef struct feudc_type {
  // capture
  void (*capture)(
      int argc,
      char **argv); // capture the arguments passed so feudc can function

  // set
  char **flags;   // Set flags for feudc to look out for
  char **options; // Set options for feudc to look out for

  // oflags (option flags)
  struct oflag {
    char *option;
    char *flag;
  } *oflags;

  // catch
  void (*catch_flags)(char **flags, // Catch a flag specifed in feudc.flags
                      void (*function)(void)); // execute a function

  void (*catch_options)(
      char **flags,            // Catch an option specified in feudc.options and
      void (*function)(void)); // execute a function

} feudc_type;

extern feudc_type feudc;

#endif // FEUDC_H
