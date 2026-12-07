#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

int test_arecord() {
    char *fail = "no soundcards found";
    char buffer[256]; //storage for each line of output

    //Added "2>&1" so error messages (stderr) are also captured by popen
    FILE *fp = popen("arecord -L 2>&1", "r");
    if (fp == NULL) {
        perror("popen failed");
        return 1;
    }

    // Read the command output line by line
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Check for fail in current ilne
        if (strstr(buffer, fail) != NULL) {
            printf("Error: No soundcards were found.\n");
            int status = pclose(fp);

            if (status == -1) {
              perror("pclose failed after no soundcards found");
            }
            
            return 1; // Stop reading early if fail found
        }
    }

    // Close the stream
    int status = pclose(fp);
    if (status == -1) {
        perror("pclose failed");
        return 1;
    }

    printf("Soundcards detected!\n");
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
