// Builds the documented routine-webhook JSON body. Does not invent a chat API.
#pragma once

#include <stdbool.h>
#include <stddef.h>

#define WEBHOOK_TEXT_MAX 4000
#define WEBHOOK_BODY_MAX 4200

bool webhook_build_body(const char *bot_name, const char *text, char *out, size_t out_size);
