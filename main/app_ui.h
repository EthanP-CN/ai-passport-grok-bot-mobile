#pragma once

#include "app_config.h"
#include "app_nav.h"

void app_ui_init(void);
void app_ui_show(const app_nav_t *nav, const app_config_t *cfg, const char *status);
void app_ui_set_battery(int soc_percent);
