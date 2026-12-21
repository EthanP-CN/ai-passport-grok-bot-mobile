// Runtime bot list. Starts empty; a later connection layer may bind real robots.
// This module does not invent names, identifiers, or network endpoints.
#pragma once

#include <stdbool.h>
#include <stddef.h>

#define BOT_CATALOG_MAX 16
#define BOT_ID_MAX 48
#define BOT_NAME_MAX 33

typedef struct {
    char id[BOT_ID_MAX];
    char name[BOT_NAME_MAX];
} bot_entry_t;

void bot_catalog_reset(void);
bool bot_catalog_bind(const bot_entry_t *entries, size_t count);
size_t bot_catalog_count(void);
const bot_entry_t *bot_catalog_get(size_t index);
