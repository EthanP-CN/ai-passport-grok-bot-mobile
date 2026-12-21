#include "hold_talk.h"

#include "bsp_audio.h"

#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include <stdint.h>

static const char *TAG = "hold_talk";
static TaskHandle_t s_task;
static volatile bool s_run;
static volatile bool s_active;

static void hold_task(void *arg) {
    (void)arg;
    int16_t chunk[256];
    if (bsp_audio_set_format(16000, 16, 1) != ESP_OK) {
        ESP_LOGW(TAG, "audio format failed");
        s_active = false;
        s_task = NULL;
        vTaskDelete(NULL);
        return;
    }
    s_active = true;
    while (s_run) {
        // Drain the microphone while the key is held. Samples are discarded:
        // this chip has no supported on-device speech-to-text path.
        if (bsp_audio_read(chunk, sizeof(chunk)) != ESP_OK) break;
    }
    s_active = false;
    s_task = NULL;
    vTaskDelete(NULL);
}

bool hold_talk_init(void) {
    return bsp_audio_init() == ESP_OK;
}

void hold_talk_start(void) {
    if (s_task) return;
    s_run = true;
    if (xTaskCreate(hold_task, "hold_talk", 4096, NULL, 5, &s_task) != pdPASS) {
        s_run = false;
        s_task = NULL;
    }
}

void hold_talk_stop(void) {
    s_run = false;
}

bool hold_talk_active(void) {
    return s_active;
}

bool hold_talk_take_text(char *out, unsigned out_size) {
    (void)out;
    (void)out_size;
    return false;
}
