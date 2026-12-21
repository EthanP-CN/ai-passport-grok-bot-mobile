#include "app_store.h"

#include "nvs.h"

static const char *NVS_NS = "grokbot";

static bool nvs_get_str_field(nvs_handle_t nvs, const char *key, char *dst, size_t dst_size) {
    size_t len = dst_size;
    esp_err_t err = nvs_get_str(nvs, key, dst, &len);
    if (err == ESP_ERR_NVS_NOT_FOUND) {
        dst[0] = '\0';
        return true;
    }
    return err == ESP_OK;
}

bool app_store_load(app_config_t *cfg) {
    if (!cfg) return false;
    app_config_clear_mem(cfg);

    nvs_handle_t nvs;
    if (nvs_open(NVS_NS, NVS_READONLY, &nvs) != ESP_OK) return false;
    bool ok = nvs_get_str_field(nvs, "ssid", cfg->ssid, sizeof(cfg->ssid)) &&
              nvs_get_str_field(nvs, "pass", cfg->password, sizeof(cfg->password)) &&
              nvs_get_str_field(nvs, "bot", cfg->bot_name, sizeof(cfg->bot_name)) &&
              nvs_get_str_field(nvs, "url", cfg->webhook_url, sizeof(cfg->webhook_url)) &&
              nvs_get_str_field(nvs, "key", cfg->webhook_key, sizeof(cfg->webhook_key));
    nvs_close(nvs);
    return ok;
}

bool app_store_save(const app_config_t *cfg) {
    if (!app_config_ready(cfg)) return false;

    nvs_handle_t nvs;
    if (nvs_open(NVS_NS, NVS_READWRITE, &nvs) != ESP_OK) return false;
    bool ok = nvs_set_str(nvs, "ssid", cfg->ssid) == ESP_OK &&
              nvs_set_str(nvs, "pass", cfg->password) == ESP_OK &&
              nvs_set_str(nvs, "bot", cfg->bot_name) == ESP_OK &&
              nvs_set_str(nvs, "url", cfg->webhook_url) == ESP_OK &&
              nvs_set_str(nvs, "key", cfg->webhook_key) == ESP_OK &&
              nvs_commit(nvs) == ESP_OK;
    nvs_close(nvs);
    return ok;
}

bool app_store_erase(void) {
    nvs_handle_t nvs;
    if (nvs_open(NVS_NS, NVS_READWRITE, &nvs) != ESP_OK) return false;
    bool ok = nvs_erase_all(nvs) == ESP_OK && nvs_commit(nvs) == ESP_OK;
    nvs_close(nvs);
    return ok;
}
