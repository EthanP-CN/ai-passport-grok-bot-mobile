#include <assert.h>
#include <string.h>

#include "bot_catalog.h"

int main(void) {
    bot_catalog_reset();
    assert(bot_catalog_count() == 0);
    assert(bot_catalog_get(0) == NULL);

    bot_entry_t one = {0};
    strcpy(one.id, "bot-1");
    strcpy(one.name, "测试");
    assert(bot_catalog_bind(&one, 1));
    assert(bot_catalog_count() == 1);
    assert(strcmp(bot_catalog_get(0)->name, "测试") == 0);

    bot_entry_t bad = {0};
    strcpy(bad.id, "bot-2");
    assert(!bot_catalog_bind(&bad, 1));
    assert(bot_catalog_count() == 1);

    assert(bot_catalog_bind(NULL, 0));
    assert(bot_catalog_count() == 0);

    bot_entry_t many[BOT_CATALOG_MAX + 1];
    memset(many, 0, sizeof(many));
    assert(!bot_catalog_bind(many, BOT_CATALOG_MAX + 1));
    return 0;
}
