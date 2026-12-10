#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include "stdbool.h"
#include "include/record.h"

static pid_t rec_pid = -1;

int start_record(const char *path) {
  pid_t pid;

  if (rec_pid > 0) {
    fprintf(stderr, "Already recording\n");
    return 1;
  }

  pid = fork();
  if (pid < 0) {
    perror("fork failed");
    return 1;
  }

  if (pid == 0) {
    execlp("arecord", "arecord", "-f", "cd", path, (char *)NULL);
    perror("exec arecord failed");
    _exit(127);
  }

  rec_pid = pid;
  return 0;
}

int stop_record(void) {
  int status;

  if (rec_pid <= 0)
    return 0;

  if (kill(rec_pid, SIGINT) < 0)
    perror("kill failed");

  // Wait so the WAV header is finalized before anyone reads the file
  if (waitpid(rec_pid, &status, 0) < 0) {
    perror("waitpid failed");
    rec_pid = -1;
    return 1;
  }

  rec_pid = -1;
  return 0;
}

bool is_recording(void) {
  return rec_pid > 0;
}
