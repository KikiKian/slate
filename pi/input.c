#include <stdio.h>
#include <gpoid.h>
#include <unistd.h>
#include <stdbool.h>

#define CHIP_NAME "gpiochip0"
#define BUTTON_PIN 17

void start_record() {
  return;
}

void end_record() {
  return;
}

//depends in libgpiod which is a linux only modul
int input() {
  int val, last_val = 1;
  bool start_press = false; 
  struct gpiod_chip *chip;
  struct gpiod_line *line;

  chip = gpiod_chip_open_by_name(CHIP_NAME);
  if (!chip) {
        perror("Failed to open gpiochip0");
        return 1;
  }

  line = gpiod_chip_get_line(chip, BUTTON_PIN);

  if (!line) {
    perror("could not fetch line");
    gpiod_close_chip(chip);
    return 1;
  }
  
  if (gpiod_line_request_input_flags(line, "button_reader",
          GPIOD_LINE_REQUEST_FLAG_BIAS_PULL_UP) < 0) {
    perror("Failed to request line as input");
    gpiod_chip_close(chip);
    return 1;
  }

  printf("listening for button press on GPIO %d ...", BUTTON_PIN);

  while (1) {
    val = gpiod_line_request_get_value(line);
    
    if (val < 0 ) {
      perror("Error reading line value");
      return 1;
    }

    if (val != last_val) {
      if (val == 0) {
        printf("button pressed!");
        start_record();
      } else {
        printf("button released");
        if (start_press) {
          end_record();
        }
      }
      
    }
    
  }

    
}
