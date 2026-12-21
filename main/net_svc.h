#pragma once

#include "app_config.h"

#include <stdbool.h>

typedef void (*net_status_cb_t)(const char *status);

bool net_svc_init(net_status_cb_t cb);
bool net_svc_connect_sta(const app_config_t *cfg);
bool net_svc_start_portal(void);
void net_svc_stop_portal(void);
bool net_svc_sta_ready(void);
// Posts the documented webhook. `text` must be real recognized speech; empty text is rejected.
bool net_svc_post_webhook(const app_config_t *cfg, const char *text);
bool net_svc_take_pending_config(app_config_t *cfg);
