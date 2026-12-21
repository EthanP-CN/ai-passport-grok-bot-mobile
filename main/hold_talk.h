#pragma once

#include <stdbool.h>

bool hold_talk_init(void);
void hold_talk_start(void);
void hold_talk_stop(void);
bool hold_talk_active(void);
// Always false on this ESP32-C3 build: no on-device speech recognition is available.
bool hold_talk_take_text(char *out, unsigned out_size);
