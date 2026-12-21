#pragma once

#include <stdbool.h>

typedef enum {
    APP_NAV_INPUT_OTHER = 0,
    APP_NAV_INPUT_UP_LONG,
    APP_NAV_INPUT_DOWN_CLICK,
    APP_NAV_INPUT_OK_CLICK,
    APP_NAV_INPUT_OK_LONG,
    APP_NAV_INPUT_OK_PRESS,
    APP_NAV_INPUT_OK_RELEASE,
} app_nav_input_t;

typedef enum {
    APP_NAV_ACTION_NONE = 0,
    APP_NAV_ACTION_REFRESH,
    APP_NAV_ACTION_HOLD_START,
    APP_NAV_ACTION_HOLD_STOP,
    APP_NAV_ACTION_START_PORTAL,
    APP_NAV_ACTION_CLEAR_CONFIG,
} app_nav_action_t;

typedef enum {
    APP_PAGE_TALK = 0,
    APP_PAGE_CONFIG,
} app_page_t;

typedef struct {
    app_page_t page;
} app_nav_t;

void app_nav_init(app_nav_t *nav);
app_nav_action_t app_nav_handle(app_nav_t *nav, app_nav_input_t input);
