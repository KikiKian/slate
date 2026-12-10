#include "include/input.h"
#include "include/record.h"
#include "stdbool.h"

int main(void) {
  bool c;
  button_init();

  c = button_poll();
  while (1) {
    switch (c) {
      case true:
        start_record("output.wav");
        break;
      case false && is_recording():
        stop_record();
        break;
    }
  }
  return 0;
}
