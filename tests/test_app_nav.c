#include <assert.h>

#include "app_nav.h"

int main(void) {
    app_nav_t nav;
    app_nav_init(&nav, 0);

    app_nav_result_t result = app_nav_handle(&nav, APP_NAV_INPUT_DOWN_CLICK);
    assert(result.action == APP_NAV_ACTION_NONE);
    assert(nav.page == APP_PAGE_LIST);

    result = app_nav_handle(&nav, APP_NAV_INPUT_OK_CLICK);
    assert(result.action == APP_NAV_ACTION_NONE);
    assert(nav.page == APP_PAGE_LIST);

    app_nav_set_count(&nav, 3);
    result = app_nav_handle(&nav, APP_NAV_INPUT_UP_CLICK);
    assert(result.action == APP_NAV_ACTION_REFRESH);
    assert(nav.selected == 0);

    result = app_nav_handle(&nav, APP_NAV_INPUT_DOWN_CLICK);
    assert(nav.selected == 1);
    result = app_nav_handle(&nav, APP_NAV_INPUT_DOWN_CLICK);
    assert(nav.selected == 2);
    result = app_nav_handle(&nav, APP_NAV_INPUT_DOWN_CLICK);
    assert(nav.selected == 2);

    result = app_nav_handle(&nav, APP_NAV_INPUT_OK_CLICK);
    assert(result.action == APP_NAV_ACTION_ENTER_CHAT);
    assert(nav.page == APP_PAGE_CHAT);
    assert(result.index == 2);

    result = app_nav_handle(&nav, APP_NAV_INPUT_DOWN_CLICK);
    assert(result.action == APP_NAV_ACTION_NONE);
    assert(nav.page == APP_PAGE_CHAT);

    result = app_nav_handle(&nav, APP_NAV_INPUT_OK_LONG);
    assert(result.action == APP_NAV_ACTION_EXIT_CHAT);
    assert(nav.page == APP_PAGE_LIST);
    assert(nav.selected == 2);
    return 0;
}
