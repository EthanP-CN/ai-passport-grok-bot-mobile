// List/chat navigation for the remote-chat application. Independent of LVGL.
#pragma once

#include <stdbool.h>
#include <stddef.h>

typedef enum {
    APP_NAV_INPUT_OTHER = 0,
    APP_NAV_INPUT_UP_CLICK,
    APP_NAV_INPUT_DOWN_CLICK,
    APP_NAV_INPUT_OK_CLICK,
    APP_NAV_INPUT_OK_LONG,
} app_nav_input_t;

typedef enum {
    APP_NAV_ACTION_NONE = 0,
    APP_NAV_ACTION_REFRESH,
    APP_NAV_ACTION_ENTER_CHAT,
    APP_NAV_ACTION_EXIT_CHAT,
} app_nav_action_t;

typedef enum {
    APP_PAGE_LIST = 0,
    APP_PAGE_CHAT,
} app_page_t;

typedef struct {
    app_page_t page;
    size_t selected;
    size_t count;
} app_nav_t;

typedef struct {
    app_nav_action_t action;
    size_t index;
} app_nav_result_t;

void app_nav_init(app_nav_t *nav, size_t count);
void app_nav_set_count(app_nav_t *nav, size_t count);
app_nav_result_t app_nav_handle(app_nav_t *nav, app_nav_input_t input);
