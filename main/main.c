// One-way Grok Bot send shell. Reuses the BSP; the demo test menu is not used.
#include "app_config.h"
#include "app_nav.h"
#include "app_store.h"
#include "app_ui.h"
#include "bsp_battery.h"
#include "bsp_button.h"
#include "bsp_display.h"
#include "bsp_i2c.h"
#include "bsp_pins.h"
#include "hold_talk.h"
#include "key_guard.h"
#include "net_svc.h"

#include "esp_log.h"
#include "esp_sleep.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"

#include <string.h>

static const char *TAG = "grok_chat";
#define INPUT_QUEUE_DEPTH 8
#define KEY_GUARD_MAX_US (10LL * 1000 * 1000)

typedef struct {
    bsp_btn_t btn;
    bsp_btn_ev_t event;
} input_event_t;

static QueueHandle_t s_input_queue;
static TaskHandle_t s_input_task;
static volatile bool s_input_ready;
static app_nav_t s_nav;
static app_config_t s_cfg;
static key_guard_t s_key_guard;
static char s_status[48];

static void set_status(const char *text) {
    if (!text) return;
    strlcpy(s_status, text, sizeof(s_status));
    if (!bsp_lvgl_lock(300)) return;
    app_ui_show(&s_nav, &s_cfg, s_status);
    bsp_lvgl_unlock();
}

static app_nav_input_t map_input(bsp_btn_t btn, bsp_btn_ev_t event) {
    if (btn == BSP_BTN_OK && event == BSP_BTN_PRESS) return APP_NAV_INPUT_OK_PRESS;
    if (btn == BSP_BTN_OK && event == BSP_BTN_RELEASE) return APP_NAV_INPUT_OK_RELEASE;
    if (btn == BSP_BTN_OK && event == BSP_BTN_LONG) return APP_NAV_INPUT_OK_LONG;
    if (btn == BSP_BTN_OK && event == BSP_BTN_CLICK) return APP_NAV_INPUT_OK_CLICK;
    if (btn == BSP_BTN_UP && event == BSP_BTN_LONG) return APP_NAV_INPUT_UP_LONG;
    if (btn == BSP_BTN_DOWN && event == BSP_BTN_CLICK) return APP_NAV_INPUT_DOWN_CLICK;
    return APP_NAV_INPUT_OTHER;
}

static void refresh_ui(void) {
    app_ui_set_battery(bsp_battery_soc());
    app_ui_show(&s_nav, &s_cfg, s_status);
}

static void apply_pending_config(void) {
    app_config_t pending;
    if (!net_svc_take_pending_config(&pending)) return;
    if (!app_store_save(&pending)) {
        set_status("保存失败");
        app_config_clear_mem(&pending);
        return;
    }
    s_cfg = pending;
    app_config_clear_mem(&pending);
    net_svc_stop_portal();
    if (net_svc_connect_sta(&s_cfg)) {
        set_status("已连接");
    } else {
        set_status("WiFi失败");
    }
}

static void process_input(const input_event_t *input) {
    apply_pending_config();
    app_nav_action_t action = app_nav_handle(&s_nav, map_input(input->btn, input->event));
    if (action == APP_NAV_ACTION_NONE) return;

    if (action == APP_NAV_ACTION_HOLD_START) {
        if (!app_config_ready(&s_cfg)) {
            set_status("请先配置");
            return;
        }
        hold_talk_start();
        set_status("正在听");
        return;
    }
    if (action == APP_NAV_ACTION_HOLD_STOP) {
        hold_talk_stop();
        char text[8];
        if (hold_talk_take_text(text, sizeof(text)) &&
            net_svc_post_webhook(&s_cfg, text)) {
            set_status("已发送");
        } else {
            // Exact gap: ESP32-C3 has no supported on-device speech recognition,
            // and the webhook needs text. Do not invent a transcript or send empty audio.
            set_status("本机无法识别语音未发送");
        }
        return;
    }
    if (action == APP_NAV_ACTION_START_PORTAL) {
        if (net_svc_start_portal()) set_status("热点已开");
        else set_status("热点失败");
        return;
    }
    if (action == APP_NAV_ACTION_CLEAR_CONFIG) {
        app_store_erase();
        app_config_clear_mem(&s_cfg);
        set_status("已清除");
        return;
    }

    if (!bsp_lvgl_lock(500)) return;
    refresh_ui();
    bsp_lvgl_unlock();
}

static void input_task(void *arg) {
    (void)arg;
    input_event_t input;
    for (;;) {
        if (xQueueReceive(s_input_queue, &input, portMAX_DELAY) == pdTRUE) {
            process_input(&input);
        }
    }
}

static void on_key(bsp_btn_t btn, bsp_btn_ev_t ev, void *user) {
    (void)user;
    if (key_guard_consume(&s_key_guard, ev == BSP_BTN_RELEASE, esp_timer_get_time())) {
        return;
    }
    if (!s_input_ready || !s_input_queue) return;
    const input_event_t input = { .btn = btn, .event = ev };
    (void)xQueueSend(s_input_queue, &input, 0);
}

static void battery_timer(void *arg) {
    (void)arg;
    apply_pending_config();
    if (!bsp_lvgl_lock(200)) return;
    app_ui_set_battery(bsp_battery_soc());
    bsp_lvgl_unlock();
}

static void boot_task(void *arg) {
    (void)arg;
    if (app_config_ready(&s_cfg)) {
        set_status("正在联网");
        if (net_svc_connect_sta(&s_cfg)) set_status("已连接");
        else set_status("WiFi失败");
    }
    vTaskDelete(NULL);
}

void app_main(void) {
    ESP_LOGI(TAG, "Grok Bot one-way send start");
    const uint32_t wake_causes = esp_sleep_get_wakeup_causes();
    if (wake_causes & (1u << ESP_SLEEP_WAKEUP_GPIO)) {
        key_guard_arm(&s_key_guard, esp_timer_get_time(), KEY_GUARD_MAX_US);
    }

    bsp_i2c_init();
    if (bsp_display_init() != ESP_OK || !bsp_lvgl_init()) {
        ESP_LOGE(TAG, "display init failed MOSI=%d SCLK=%d CS=%d DC=%d BL=%d",
                 BSP_LCD_MOSI, BSP_LCD_SCLK, BSP_LCD_CS, BSP_LCD_DC, BSP_LCD_BL);
        return;
    }
    bsp_display_backlight(80);

    app_nav_init(&s_nav);
    app_config_clear_mem(&s_cfg);
    s_status[0] = '\0';

    if (!net_svc_init(NULL)) {
        ESP_LOGE(TAG, "network init failed");
    } else {
        app_store_load(&s_cfg);
    }

    s_input_queue = xQueueCreate(INPUT_QUEUE_DEPTH, sizeof(input_event_t));
    if (!s_input_queue ||
        xTaskCreate(input_task, "chat_input", 6144, NULL, 5, &s_input_task) != pdPASS) {
        ESP_LOGE(TAG, "input task create failed");
        return;
    }
    if (bsp_button_init(on_key, NULL) != ESP_OK) {
        ESP_LOGE(TAG, "button init failed");
        return;
    }
    if (s_key_guard.armed) {
        const bool released = bsp_button_read_mv() >= BSP_BTN_MV_RELEASED_MIN;
        key_guard_sync_released(&s_key_guard, released);
    }

    if (!hold_talk_init()) {
        ESP_LOGW(TAG, "audio init failed");
    }
    if (bsp_battery_init() != ESP_OK) {
        ESP_LOGW(TAG, "battery unavailable");
    }

    if (bsp_lvgl_lock(1000)) {
        app_ui_init();
        refresh_ui();
        bsp_lvgl_unlock();
        s_input_ready = true;
    }

    xTaskCreate(boot_task, "boot_net", 6144, NULL, 4, NULL);

    const esp_timer_create_args_t timer_args = {
        .callback = battery_timer,
        .name = "battery_ui",
    };
    esp_timer_handle_t timer;
    if (esp_timer_create(&timer_args, &timer) == ESP_OK) {
        esp_timer_start_periodic(timer, 5 * 1000 * 1000);
    }
}
