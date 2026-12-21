#include "app_config.h"

#include <string.h>

void app_config_clear_mem(app_config_t *cfg) {
    if (cfg) memset(cfg, 0, sizeof(*cfg));
}

bool app_config_url_ok(const char *url) {
    if (!url) return false;
    if (strncmp(url, "https://", 8) != 0) return false;
    return strlen(url) > 8 && strlen(url) < APP_CFG_URL_MAX;
}

bool app_config_ready(const app_config_t *cfg) {
    if (!cfg) return false;
    return cfg->ssid[0] && cfg->bot_name[0] && cfg->webhook_key[0] &&
           app_config_url_ok(cfg->webhook_url);
}
