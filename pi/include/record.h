#pragma once

#include <stdbool.h>

int start_record(const char *path);
int stop_record(void);
bool is_recording(void);
