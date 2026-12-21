#include "app_ui.h"

#include "lvgl.h"

#include <string.h>

LV_FONT_DECLARE(app_font_16);
LV_FONT_DECLARE(app_font_20);

#define COLOR_BG 0x10141C
#define COLOR_TEXT 0xF4F1EA
#define COLOR_MUTED 0xA8B0BA
#define COLOR_ACCENT 0xE2B15A

static lv_obj_t *s_screen;
static lv_obj_t *s_title;
static lv_obj_t *s_battery;
static lv_obj_t *s_body;
static lv_obj_t *s_hint;
static lv_font_t s_font_16;
static lv_font_t s_font_20;
static int s_battery_soc = -1;

static void apply_font(lv_obj_t *obj, const lv_font_t *font) {
    lv_obj_set_style_text_font(obj, font, LV_PART_MAIN | LV_STATE_DEFAULT);
}

static bool text_supported(const char *text) {
    if (!text) return false;
    const unsigned char *p = (const unsigned char *)text;
    while (*p) {
        uint32_t cp = 0;
        if (*p < 0x80) {
            cp = *p++;
        } else if ((*p & 0xE0) == 0xC0 && p[1]) {
            cp = ((*p & 0x1F) << 6) | (p[1] & 0x3F);
            p += 2;
        } else if ((*p & 0xF0) == 0xE0 && p[1] && p[2]) {
            cp = ((*p & 0x0F) << 12) | ((p[1] & 0x3F) << 6) | (p[2] & 0x3F);
            p += 3;
        } else {
            return false;
        }
        lv_font_glyph_dsc_t glyph = {0};
        if (!lv_font_get_glyph_dsc(&s_font_16, &glyph, cp, 0) || glyph.is_placeholder) {
            return false;
        }
    }
    return true;
}

static void refresh_battery_label(void) {
    if (!s_battery) return;
    if (s_battery_soc < 0) {
        lv_label_set_text(s_battery, "--");
        return;
    }
    lv_label_set_text_fmt(s_battery, "%d%%", s_battery_soc);
}

void app_ui_init(void) {
    s_font_16 = app_font_16;
    s_font_16.fallback = &lv_font_montserrat_14;
    s_font_20 = app_font_20;
    s_font_20.fallback = &lv_font_montserrat_20;

    s_screen = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(s_screen, lv_color_hex(COLOR_BG), 0);
    lv_obj_set_style_bg_opa(s_screen, LV_OPA_COVER, 0);
    lv_obj_clear_flag(s_screen, LV_OBJ_FLAG_SCROLLABLE);

    s_title = lv_label_create(s_screen);
    apply_font(s_title, &s_font_20);
    lv_obj_set_style_text_color(s_title, lv_color_hex(COLOR_ACCENT), 0);
    lv_obj_align(s_title, LV_ALIGN_TOP_LEFT, 16, 16);

    s_battery = lv_label_create(s_screen);
    apply_font(s_battery, &s_font_16);
    lv_obj_set_style_text_color(s_battery, lv_color_hex(COLOR_MUTED), 0);
    lv_obj_align(s_battery, LV_ALIGN_TOP_RIGHT, -16, 18);

    s_body = lv_label_create(s_screen);
    apply_font(s_body, &s_font_16);
    lv_obj_set_style_text_color(s_body, lv_color_hex(COLOR_TEXT), 0);
    lv_obj_set_style_text_align(s_body, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_width(s_body, 208);
    lv_obj_align(s_body, LV_ALIGN_CENTER, 0, -8);

    s_hint = lv_label_create(s_screen);
    apply_font(s_hint, &s_font_16);
    lv_obj_set_style_text_color(s_hint, lv_color_hex(COLOR_MUTED), 0);
    lv_obj_set_style_text_align(s_hint, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_align(s_hint, LV_ALIGN_BOTTOM_MID, 0, -18);

    lv_screen_load(s_screen);
    refresh_battery_label();
}

void app_ui_show(const app_nav_t *nav, const app_config_t *cfg, const char *status) {
    if (!nav || !s_screen) return;

    if (nav->page == APP_PAGE_CONFIG) {
        lv_label_set_text(s_title, "配置");
        lv_label_set_text(s_body,
                          "手机连接热点\nPassport-Setup\n打开 192.168.4.1\n填写名称和地址密钥");
        lv_label_set_text(s_hint, "确认键开启热点\n下键清除配置\n长按确认返回");
        refresh_battery_label();
        return;
    }

    lv_label_set_text(s_title, "对话");
    const char *name = (cfg && cfg->bot_name[0] && text_supported(cfg->bot_name))
                           ? cfg->bot_name
                           : ((cfg && cfg->bot_name[0]) ? "名称暂无法显示" : "尚未配置");
    if (status && status[0]) {
        lv_label_set_text_fmt(s_body, "%s\n%s", name, status);
    } else if (cfg && app_config_ready(cfg)) {
        lv_label_set_text_fmt(s_body, "%s\n按住确认说话\n回复请在电脑查看", name);
    } else {
        lv_label_set_text_fmt(s_body, "%s\n长按上键进入配置", name);
    }
    lv_label_set_text(s_hint, "按住确认说话\n长按上键配置");
    refresh_battery_label();
}

void app_ui_set_battery(int soc_percent) {
    s_battery_soc = soc_percent;
    refresh_battery_label();
}
