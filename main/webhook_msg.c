#include "webhook_msg.h"

#include <stdio.h>
#include <string.h>

static bool append_escaped(char *out, size_t out_size, size_t *used, const char *src) {
    for (const unsigned char *p = (const unsigned char *)src; *p; p++) {
        const char *esc = NULL;
        char tmp[2] = { (char)*p, 0 };
        if (*p == '"' || *p == '\\') {
            static char pair[3];
            pair[0] = '\\';
            pair[1] = (char)*p;
            pair[2] = 0;
            esc = pair;
        } else if (*p < 0x20) {
            return false;
        } else {
            esc = tmp;
        }
        size_t n = strlen(esc);
        if (*used + n + 1 > out_size) return false;
        memcpy(out + *used, esc, n);
        *used += n;
        out[*used] = '\0';
    }
    return true;
}

bool webhook_build_body(const char *bot_name, const char *text, char *out, size_t out_size) {
    if (!bot_name || !text || !out || out_size < 16) return false;
    if (!bot_name[0] || !text[0]) return false;
    if (strlen(text) > WEBHOOK_TEXT_MAX) return false;

    size_t used = 0;
    out[0] = '\0';
    const char *prefix = "{\"bot\":\"";
    if (strlen(prefix) + 1 > out_size) return false;
    memcpy(out, prefix, strlen(prefix) + 1);
    used = strlen(prefix);
    if (!append_escaped(out, out_size, &used, bot_name)) return false;
    const char *mid = "\",\"text\":\"";
    if (used + strlen(mid) + 1 > out_size) return false;
    memcpy(out + used, mid, strlen(mid) + 1);
    used += strlen(mid);
    if (!append_escaped(out, out_size, &used, text)) return false;
    if (used + 3 > out_size) return false;
    out[used++] = '"';
    out[used++] = '}';
    out[used] = '\0';
    return true;
}
