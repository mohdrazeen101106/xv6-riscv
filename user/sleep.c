#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int ticks = 0;
  char *p;

  if (argc != 2) {
    fprintf(2, "usage: sleep ticks\n");
    exit(1);
  }

  // Validate the entire argument before using atoi, since atoi returns zero
  // both for invalid input and for the valid argument "0".
  p = argv[1];
  if (*p == '+' || *p == '-')
    p++;
  if (*p == '\0') {
    fprintf(2, "sleep: invalid number of ticks\n");
    exit(1);
  }
  for (; *p != '\0'; p++) {
    if (*p < '0' || *p > '9') {
      fprintf(2, "sleep: invalid number of ticks\n");
      exit(1);
    }
  }

  ticks = atoi(argv[1]);
  if (ticks < 0) {
    fprintf(2, "sleep: ticks must be non-negative\n");
    exit(1);
  }
  if (pause(ticks) < 0) {
    fprintf(2, "sleep: pause failed\n");
    exit(1);
  }
  exit(0);
}
