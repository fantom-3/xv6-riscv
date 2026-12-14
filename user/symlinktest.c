#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

static int
check(int passed, const char *name)
{
  printf("%s: %s\n", name, passed ? "OK" : "FAIL");
  return !passed;
}

static int
open_fails(const char *path)
{
  int fd = open(path, O_RDONLY);
  if (fd < 0)
    return 1;

  close(fd);
  return 0;
}

int
main(void)
{
  struct stat direct, through;
  int failures = 0;

  if (mkdir("/slt_cases") < 0) {
    fprintf(2, "cannot create /slt_cases\n");
    exit(1);
  }

  failures += check(symlink("/README", "/slt_cases/base") == 0 &&
                    symlink("base", "/slt_cases/chain") == 0 &&
                    stat("/README", &direct) == 0 &&
                    stat("/slt_cases/chain", &through) == 0 &&
                    direct.dev == through.dev &&
                    direct.ino == through.ino,
                    "chain");

  failures += check(symlink("missing", "/slt_cases/dangling") == 0 &&
                    open_fails("/slt_cases/dangling"), "missing target");

  failures += check(symlink("b", "/slt_cases/a") == 0 &&
                    symlink("a", "/slt_cases/b") == 0 &&
                    open_fails("/slt_cases/a"), "cycle");

  failures += check(symlink("..", "/slt_cases/dirlink") == 0 &&
                    stat("/README", &direct) == 0 &&
                    stat("/slt_cases/dirlink/README", &through) == 0 &&
                    direct.dev == through.dev &&
                    direct.ino == through.ino &&
                    chdir("/slt_cases/dirlink") == 0,
                    "directory link");

  unlink("/slt_cases/dirlink");

  unlink("/slt_cases/base");
  unlink("/slt_cases/chain");
  unlink("/slt_cases/dangling");
  unlink("/slt_cases/a");
  unlink("/slt_cases/b");
  unlink("/slt_cases");

  exit(failures != 0);
}