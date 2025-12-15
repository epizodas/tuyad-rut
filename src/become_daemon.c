#include "../include/become_daemon.h"
#include <fcntl.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

#define BD_MAX_CLOSE 8192

int become_daemon(int flags) {
  int maxfd, fd;

  switch (fork()) {
  case -1:
    return -1;
  case 0:
    break;
  default:
    _exit(EXIT_SUCCESS);
  }

  if (setsid() == -1)
    return -1;

  switch (fork()) {
  case -1:
    return -1;
  case 0:
    break;
  default:
    _exit(EXIT_SUCCESS);
  }

  if (!(flags & BD_NO_UMASK0))
    umask(0);

  if (!(flags & BD_NO_CHDIR))
    chdir("/");

  if (!(flags & BD_NO_CLOSE_FILES)) {
    maxfd = sysconf(_SC_OPEN_MAX);
    if (maxfd == -1)
      maxfd = BD_MAX_CLOSE;
    for (fd = 0; fd < maxfd; fd++)
      close(fd);
  }

  if (!(flags & BD_NO_REOPEN_STD_FDS)) {
    fd = open("/dev/null", O_RDWR);
    if (fd < 0)
      return -1;

    if (dup2(fd, STDIN_FILENO) < 0)
      return -2;
    if (dup2(fd, STDOUT_FILENO) < 0)
      return -3;
    if (dup2(fd, STDERR_FILENO) < 0)
      return -4;

    if (fd > 2)
      close(fd);
  }

  return 0;
}
