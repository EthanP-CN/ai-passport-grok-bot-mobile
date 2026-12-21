#include "net_svc.h"

#include "webhook_msg.h"

#include "esp_crt_bundle.h"
#include "esp_event.h"
#include "esp_http_client.h"
#include "esp_http_server.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include "freertos/task.h"
#include "nvs_flash.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *TAG = "net_svc";
static const int STA_GOT_IP = BIT0;
static EventGroupHandle_t s_events;
static httpd_handle_t s_httpd;
static net_status_cb_t s_status;
static bool s_inited;
static bool s_sta_ready;
static app_config_t s_pending;
static volatile bool s_pending_ready;

static void set_status(const char *text) {
    if (s_status) s_status(text);
}

static void wifi_event(void *arg, esp_event_base_t base, int32_t id, void *data) {
    (void)arg;
    (void)data;
    if (base == IP_EVENT && id == IP_EVENT_STA_GOT_IP) {
        s_sta_ready = true;
        if (s_events) xEventGroupSetBits(s_events, STA_GOT_IP);
        set_status("WiFi ready");
    } else if (base == WIFI_EVENT && id == WIFI_EVENT_STA_DISCONNECTED) {
        s_sta_ready = false;
    }
}

static int hex_val(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

static bool url_decode(char *dst, size_t dst_size, const char *src) {
    size_t n = 0;
    while (*src) {
        if (n + 1 >= dst_size) return false;
        if (*src == '+') {
            dst[n++] = ' ';
            src++;
        } else if (*src == '%' && hex_val(src[1]) >= 0 && hex_val(src[2]) >= 0) {
            dst[n++] = (char)((hex_val(src[1]) << 4) | hex_val(src[2]));
            src += 3;
        } else {
            dst[n++] = *src++;
        }
    }
    dst[n] = '\0';
    return true;
}

static bool form_field(const char *body, const char *key, char *dst, size_t dst_size) {
    char pattern[24];
    snprintf(pattern, sizeof(pattern), "%s=", key);
    const char *p = strstr(body, pattern);
    if (!p) return false;
    p += strlen(pattern);
    char raw[APP_CFG_URL_MAX];
    size_t n = 0;
    while (*p && *p != '&' && n + 1 < sizeof(raw)) raw[n++] = *p++;
    raw[n] = '\0';
    return url_decode(dst, dst_size, raw);
}

static const char PORTAL_HTML[] =
    "<!DOCTYPE html><html><body>"
    "<h3>Passport setup</h3>"
    "<form method='POST' action='/save'>"
    "SSID<br><input name='ssid'><br>"
    "Password<br><input name='pass' type='password'><br>"
    "Bot name<br><input name='bot'><br>"
    "Webhook URL<br><input name='url'><br>"
    "Webhook key<br><input name='key' type='password'><br>"
    "<button type='submit'>Save</button>"
    "</form></body></html>";

static esp_err_t root_get(httpd_req_t *req) {
    httpd_resp_set_type(req, "text/html");
    return httpd_resp_send(req, PORTAL_HTML, HTTPD_RESP_USE_STRLEN);
}

static esp_err_t save_post(httpd_req_t *req) {
    if (req->content_len <= 0 || req->content_len > 768) {
        httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST, "bad length");
        return ESP_FAIL;
    }
    char *body = calloc(1, (size_t)req->content_len + 1);
    if (!body) return ESP_FAIL;
    int got = httpd_req_recv(req, body, req->content_len);
    if (got <= 0) {
        free(body);
        return ESP_FAIL;
    }

    app_config_t cfg;
    app_config_clear_mem(&cfg);
    bool ok = form_field(body, "ssid", cfg.ssid, sizeof(cfg.ssid)) &&
              form_field(body, "pass", cfg.password, sizeof(cfg.password)) &&
              form_field(body, "bot", cfg.bot_name, sizeof(cfg.bot_name)) &&
              form_field(body, "url", cfg.webhook_url, sizeof(cfg.webhook_url)) &&
              form_field(body, "key", cfg.webhook_key, sizeof(cfg.webhook_key)) &&
              app_config_ready(&cfg);
    memset(body, 0, (size_t)req->content_len + 1);
    free(body);
    if (!ok) {
        httpd_resp_sendstr(req, "invalid config");
        return ESP_OK;
    }
    s_pending = cfg;
    s_pending_ready = true;
    httpd_resp_sendstr(req, "saved");
    set_status("config saved");
    return ESP_OK;
}

bool net_svc_init(net_status_cb_t cb) {
    s_status = cb;
    if (s_inited) return true;

    esp_err_t err = nvs_flash_init();
    if (err != ESP_OK) return false;
    if (err != ESP_OK) return false;
    if (esp_netif_init() != ESP_OK) return false;
    if (esp_event_loop_create_default() != ESP_OK) return false;
    s_events = xEventGroupCreate();
    if (!s_events) return false;
    esp_netif_create_default_wifi_sta();
    esp_netif_create_default_wifi_ap();
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    if (esp_wifi_init(&cfg) != ESP_OK) return false;
    esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, wifi_event, NULL);
    esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, wifi_event, NULL);
    s_inited = true;
    return true;
}

bool net_svc_connect_sta(const app_config_t *cfg) {
    if (!s_inited || !app_config_ready(cfg)) return false;
    wifi_config_t sta = {0};
    strlcpy((char *)sta.sta.ssid, cfg->ssid, sizeof(sta.sta.ssid));
    strlcpy((char *)sta.sta.password, cfg->password, sizeof(sta.sta.password));
    s_sta_ready = false;
    xEventGroupClearBits(s_events, STA_GOT_IP);
    if (esp_wifi_set_mode(WIFI_MODE_STA) != ESP_OK) return false;
    if (esp_wifi_set_config(WIFI_IF_STA, &sta) != ESP_OK) return false;
    if (esp_wifi_start() != ESP_OK) return false;
    if (esp_wifi_connect() != ESP_OK) return false;
    EventBits_t bits = xEventGroupWaitBits(s_events, STA_GOT_IP, pdFALSE, pdTRUE,
                                           pdMS_TO_TICKS(20000));
    return (bits & STA_GOT_IP) != 0;
}

bool net_svc_start_portal(void) {
    if (!s_inited) return false;
    wifi_config_t ap = {0};
    strlcpy((char *)ap.ap.ssid, "Passport-Setup", sizeof(ap.ap.ssid));
    ap.ap.ssid_len = strlen("Passport-Setup");
    ap.ap.channel = 1;
    ap.ap.max_connection = 2;
    ap.ap.authmode = WIFI_AUTH_OPEN;
    if (esp_wifi_stop() != ESP_OK && s_sta_ready) {
        // Continue; stop can fail if Wi-Fi was never started.
    }
    if (esp_wifi_set_mode(WIFI_MODE_APSTA) != ESP_OK) return false;
    if (esp_wifi_set_config(WIFI_IF_AP, &ap) != ESP_OK) return false;
    if (esp_wifi_start() != ESP_OK) return false;

    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    config.server_port = 80;
    if (httpd_start(&s_httpd, &config) != ESP_OK) return false;
    httpd_uri_t root = { .uri = "/", .method = HTTP_GET, .handler = root_get };
    httpd_uri_t save = { .uri = "/save", .method = HTTP_POST, .handler = save_post };
    httpd_register_uri_handler(s_httpd, &root);
    httpd_register_uri_handler(s_httpd, &save);
    set_status("portal on");
    ESP_LOGI(TAG, "setup portal started");
    return true;
}

void net_svc_stop_portal(void) {
    if (s_httpd) {
        httpd_stop(s_httpd);
        s_httpd = NULL;
    }
}

bool net_svc_sta_ready(void) {
    return s_sta_ready;
}

bool net_svc_take_pending_config(app_config_t *cfg) {
    if (!s_pending_ready || !cfg) return false;
    *cfg = s_pending;
    app_config_clear_mem(&s_pending);
    s_pending_ready = false;
    return true;
}

bool net_svc_post_webhook(const app_config_t *cfg, const char *text) {
    if (!app_config_ready(cfg) || !s_sta_ready || !text || !text[0]) return false;

    char body[WEBHOOK_BODY_MAX];
    if (!webhook_build_body(cfg->bot_name, text, body, sizeof(body))) return false;

    char auth[APP_CFG_KEY_MAX + 16];
    snprintf(auth, sizeof(auth), "Bearer %s", cfg->webhook_key);

    esp_http_client_config_t http = {
        .url = cfg->webhook_url,
        .method = HTTP_METHOD_POST,
        .crt_bundle_attach = esp_crt_bundle_attach,
        .timeout_ms = 10000,
    };
    esp_http_client_handle_t client = esp_http_client_init(&http);
    if (!client) return false;
    esp_http_client_set_header(client, "Content-Type", "application/json");
    esp_http_client_set_header(client, "Authorization", auth);
    esp_http_client_set_post_field(client, body, (int)strlen(body));
    esp_err_t err = esp_http_client_perform(client);
    int status = esp_http_client_get_status_code(client);
    esp_http_client_cleanup(client);
    memset(auth, 0, sizeof(auth));
    memset(body, 0, sizeof(body));
    if (err != ESP_OK) {
        ESP_LOGW(TAG, "webhook request failed");
        return false;
    }
    ESP_LOGI(TAG, "webhook status %d", status);
    return status == 200;
}
