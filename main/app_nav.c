#include "app_nav.h"

void app_nav_init(app_nav_t *nav) {
    if (nav) nav->page = APP_PAGE_TALK;
}

app_nav_action_t app_nav_handle(app_nav_t *nav, app_nav_input_t input) {
    if (!nav) return APP_NAV_ACTION_NONE;

    if (nav->page == APP_PAGE_CONFIG) {
        if (input == APP_NAV_INPUT_OK_LONG) {
            nav->page = APP_PAGE_TALK;
            return APP_NAV_ACTION_REFRESH;
        }
        if (input == APP_NAV_INPUT_OK_CLICK) return APP_NAV_ACTION_START_PORTAL;
        if (input == APP_NAV_INPUT_DOWN_CLICK) return APP_NAV_ACTION_CLEAR_CONFIG;
        return APP_NAV_ACTION_NONE;
    }

    if (input == APP_NAV_INPUT_UP_LONG) {
        nav->page = APP_PAGE_CONFIG;
        return APP_NAV_ACTION_REFRESH;
    }
    if (input == APP_NAV_INPUT_OK_PRESS) return APP_NAV_ACTION_HOLD_START;
    if (input == APP_NAV_INPUT_OK_RELEASE) return APP_NAV_ACTION_HOLD_STOP;
    return APP_NAV_ACTION_NONE;
}
