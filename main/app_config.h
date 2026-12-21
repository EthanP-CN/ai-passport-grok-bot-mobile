// Runtime configuration stored in NVS. Secrets are never compiled in.
#pragma once

#include <stdbool.h>
#include <stddef.h>

#define APP_CFG_SSID_MAX 33
#define APP_CFG_PASS_MAX 65
#define APP_CFG_BOT_MAX 33
#define APP_CFG_URL_MAX 256
#define APP_CFG_KEY_MAX 128

typedef struct {
    char ssid[APP_CFG_SSID_MAX];
    char password[APP_CFG_PASS_MAX];
    char bot_name[APP_CFG_BOT_MAX];
    char webhook_url[APP_CFG_URL_MAX];
    char webhook_key[APP_CFG_KEY_MAX];
} app_config_t;

void app_config_clear_mem(app_config_t *cfg);
bool app_config_url_ok(const char *url);
bool app_config_ready(const app_config_t *cfg);
