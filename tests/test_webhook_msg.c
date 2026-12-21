#include <assert.h>
#include <string.h>

#include "webhook_msg.h"

int main(void) {
    char body[128];
    assert(!webhook_build_body("Bot", "", body, sizeof(body)));
    assert(webhook_build_body("Bot", "hello", body, sizeof(body)));
    assert(strcmp(body, "{\"bot\":\"Bot\",\"text\":\"hello\"}") == 0);
    assert(webhook_build_body("A\"B", "x\\y", body, sizeof(body)));
    assert(strcmp(body, "{\"bot\":\"A\\\"B\",\"text\":\"x\\\\y\"}") == 0);
    return 0;
}
