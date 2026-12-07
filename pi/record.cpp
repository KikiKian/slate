#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

int start_record() {
  FILE *fp;
  int status;
  fp = popen("arecord -f cd output.wav &", "r");
  
  if (fp == NULL) {
    perror("popen failed");
    return 1;
  }

  status = pclose(fp);
  
  if (status == -1) {
    perror("pclose failed");
    return 1;
  }
  
  return 0;
}

int stop_record() {
  FILE * fp;
  int status;
  fp = popen("pkill -INT -x arecord", "r");

  if (fp == NULL) {
    perror("popen failed");
    return 1;
  }

  status = pclose(fp);

  if (status == -1) {
    perror("pclose failed");
    return 1;
  }

  return 0;
}

int main() {
  int test_case = test_arecord();
  
  if (test_case == 1) {
    printf("Test failed.\n");
    return 1;
  }

  printf("All tests passed.\n");
  return 0;
}
