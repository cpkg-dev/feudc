#include <cpkg.h>

int packaging(void) {
  package.package_type = library;
  package.platform = all;

  package.name = "feudc";
  package.version = "0.1.0";

  package.authors = (char *[]){"Noticxs", "cpkg-team", END};
  package.maintainers = (char *[]){"Noticxs", "cpkg-team", END};
  package.description =
      "feudc, A simple C argument parser, built for cpkg, works for everyone.";
  package.licence = "GPLv3";

  package.url = "https://github.com/cpkg-dev/feudc.git";
  package.sha256sums = BLANK;
  package.source = BLANK;

  return 0;
}

int building(void) {
  build.compiler = clang;
  build.compiler_backup = gcc;

  char *library_binary =
      build.build((char *[]){"src/feudc.c", "src/compare.c", "src/find.c", END},
                  (char *[]){"O2", "Wall", "fPIC", END});

  build.install_library(library_binary);
  build.install_header("include/cpkg.h");
  build.install_man("man/feudc.3")

      return 0;
}
