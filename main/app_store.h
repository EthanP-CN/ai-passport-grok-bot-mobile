#pragma once

#include "app_config.h"

bool app_store_load(app_config_t *cfg);
bool app_store_save(const app_config_t *cfg);
bool app_store_erase(void);
