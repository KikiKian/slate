#include <stdio.h>
#include <gpiod.h>
#include <unistd.h>
#include <stdbool.h>

#include "record.h"

#define CHIP_NAME "gpiochip0"
#define BUTTON_PIN 17

static struct gpiod_chip *chip = NULL;

typedef enum { BTN_NONE, BTN_PRESSED, BTN_RELEASED } button_event;

int button_init(void) {
    if (chip != NULL) {
        return 0; // Already opened
    }
    
    chip = gpiod_chip_open_by_name(CHIP_NAME);
    if (!chip) {
        perror("Failed to open gpiochip0");
        return 1;
    }

    return 0;
}

button_event button_poll(void) {
    int val, last_val = 1;
    line = gpiod_chip_get_line(chip, BUTTON_PIN);
    if (!line) {
        perror("Could not fetch line");
        gpiod_chip_close(chip);
        return 1;
    }

    if (gpiod_line_request_input_flags(line, "button_reader",
            GPIOD_LINE_REQUEST_FLAG_BIAS_PULL_UP) < 0) {
        perror("Failed to request line as input");
        gpiod_chip_close(chip);
        return 1;
    }

    printf("Listening for button press on GPIO %d...\n", BUTTON_PIN);

    while (1) {
        val = gpiod_line_get_value(line);
        if (val < 0) {
            perror("Error reading line value");
            break;
        }

        if (val != last_val) {
            if (val == 0 && !is_recording) {
                printf("Button pressed!\n");
                is_recording = true;
                start_record("output.wav");
            } else if (val == 1 && is_recording) {
                printf("Button released!\n");
                is_recording = false;
                stop_record("output.wav");
            }
            last_val = val;
            usleep(50000);
        }

        usleep(10000);
    }

    return 0;
}

int button_close(void) {
    gpiod_line_release(line);
    gpiod_chip_close(chip);
    return 0;
}

