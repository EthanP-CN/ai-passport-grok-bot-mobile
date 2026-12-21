#include "bot_catalog.h"

#include <string.h>

static bot_entry_t s_entries[BOT_CATALOG_MAX];
static size_t s_count;

static bool copy_field(char *dst, size_t dst_size, const char *src) {
    if (!src || src[0] == '\0') return false;
    size_t len = strlen(src);
    if (len >= dst_size) return false;
    memcpy(dst, src, len + 1);
    return true;
}

void bot_catalog_reset(void) {
    memset(s_entries, 0, sizeof(s_entries));
    s_count = 0;
}

bool bot_catalog_bind(const bot_entry_t *entries, size_t count) {
    if (count > BOT_CATALOG_MAX) return false;
    if (count > 0 && entries == NULL) return false;

    bot_entry_t next[BOT_CATALOG_MAX];
    memset(next, 0, sizeof(next));
    for (size_t i = 0; i < count; i++) {
        if (!copy_field(next[i].id, BOT_ID_MAX, entries[i].id)) return false;
        if (!copy_field(next[i].name, BOT_NAME_MAX, entries[i].name)) return false;
    }

    memcpy(s_entries, next, sizeof(s_entries));
    s_count = count;
    return true;
}

size_t bot_catalog_count(void) {
    return s_count;
}

const bot_entry_t *bot_catalog_get(size_t index) {
    if (index >= s_count) return NULL;
    return &s_entries[index];
}
