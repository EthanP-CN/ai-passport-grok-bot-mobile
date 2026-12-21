#include <assert.h>

#include "app_nav.h"

int main(void) {
    app_nav_t nav;
    app_nav_init(&nav);
    assert(nav.page == APP_PAGE_TALK);

    assert(app_nav_handle(&nav, APP_NAV_INPUT_OK_PRESS) == APP_NAV_ACTION_HOLD_START);
    assert(app_nav_handle(&nav, APP_NAV_INPUT_OK_RELEASE) == APP_NAV_ACTION_HOLD_STOP);
    assert(app_nav_handle(&nav, APP_NAV_INPUT_UP_LONG) == APP_NAV_ACTION_REFRESH);
    assert(nav.page == APP_PAGE_CONFIG);

    assert(app_nav_handle(&nav, APP_NAV_INPUT_OK_CLICK) == APP_NAV_ACTION_START_PORTAL);
    assert(app_nav_handle(&nav, APP_NAV_INPUT_DOWN_CLICK) == APP_NAV_ACTION_CLEAR_CONFIG);
    assert(app_nav_handle(&nav, APP_NAV_INPUT_OK_LONG) == APP_NAV_ACTION_REFRESH);
    assert(nav.page == APP_PAGE_TALK);
    return 0;
}
