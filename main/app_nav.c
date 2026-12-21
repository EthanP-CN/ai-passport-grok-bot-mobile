#include "app_nav.h"

void app_nav_init(app_nav_t *nav, size_t count) {
    if (!nav) return;
    nav->page = APP_PAGE_LIST;
    nav->selected = 0;
    nav->count = count;
}

void app_nav_set_count(app_nav_t *nav, size_t count) {
    if (!nav) return;
    nav->count = count;
    if (count == 0) {
        nav->selected = 0;
        nav->page = APP_PAGE_LIST;
        return;
    }
    if (nav->selected >= count) nav->selected = count - 1;
}

app_nav_result_t app_nav_handle(app_nav_t *nav, app_nav_input_t input) {
    app_nav_result_t result = { .action = APP_NAV_ACTION_NONE, .index = 0 };
    if (!nav) return result;
    result.index = nav->selected;

    if (nav->page == APP_PAGE_CHAT) {
        // Returning from chat is not specified by the product request.
        // Long-press OK is the reversible default used only so the chat page
        // is not a dead end; confirm this mapping before treating it as final.
        if (input == APP_NAV_INPUT_OK_LONG) {
            nav->page = APP_PAGE_LIST;
            result.action = APP_NAV_ACTION_EXIT_CHAT;
        }
        return result;
    }

    if (nav->count == 0) return result;

    if (input == APP_NAV_INPUT_UP_CLICK) {
        if (nav->selected > 0) nav->selected--;
        result.action = APP_NAV_ACTION_REFRESH;
    } else if (input == APP_NAV_INPUT_DOWN_CLICK) {
        if (nav->selected + 1 < nav->count) nav->selected++;
        result.action = APP_NAV_ACTION_REFRESH;
    } else if (input == APP_NAV_INPUT_OK_CLICK) {
        nav->page = APP_PAGE_CHAT;
        result.action = APP_NAV_ACTION_ENTER_CHAT;
    }
    result.index = nav->selected;
    return result;
}
