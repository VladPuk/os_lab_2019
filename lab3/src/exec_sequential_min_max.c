#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(int argc, char **argv) {
  if (argc != 3) {
    printf("Usage: %s <seed> <array_size>\n", argv[0]);
    return 1;
  }

  pid_t pid = fork();
  if (pid < 0) {
    perror("fork");
    return 1;
  }

  if (pid == 0) {
    argv[0] = "./sequential_min_max";
    execv("./sequential_min_max", argv);
    perror("execv");
    _exit(1);
  }

  int status;
  waitpid(pid, &status, 0);
  if (WIFEXITED(status)) {
    printf("Child exited with status %d\n", WEXITSTATUS(status));
  }
  return 0;
}
