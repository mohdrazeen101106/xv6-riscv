#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  char buf[128];
  int n;

  (void)argc;
  (void)argv;
  n = fortune(buf, sizeof(buf));
  if (n < 0) {
    fprintf(2, "fortune: failed\n");
    exit(1);
  }
  printf("%s\n", buf);
  exit(0);
}
