#include <assert.h>
#include <string.h>

#include "app_config.h"

int main(void) {
    app_config_t cfg;
    app_config_clear_mem(&cfg);
    assert(!app_config_ready(&cfg));
    assert(!app_config_url_ok("http://example.invalid/hook"));
    assert(app_config_url_ok("https://example.invalid/hook"));

    strcpy(cfg.ssid, "lab");
    strcpy(cfg.bot_name, "OneBot");
    strcpy(cfg.webhook_url, "https://example.invalid/hook");
    assert(!app_config_ready(&cfg));
    strcpy(cfg.webhook_key, "test-key");
    assert(app_config_ready(&cfg));
    return 0;
}
