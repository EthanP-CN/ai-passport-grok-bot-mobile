#include "app_ui.h"

#include "bot_catalog.h"
#include "lvgl.h"

#include <string.h>

LV_FONT_DECLARE(app_font_16);
LV_FONT_DECLARE(app_font_20);

#define COLOR_BG 0x10141C
#define COLOR_CARD 0x1C2430
#define COLOR_CARD_SEL 0x2A6F6A
#define COLOR_TEXT 0xF4F1EA
#define COLOR_MUTED 0xA8B0BA
#define COLOR_ACCENT 0xE2B15A

static lv_obj_t *s_screen;
static lv_obj_t *s_title;
static lv_obj_t *s_battery;
static lv_obj_t *s_body;
static lv_obj_t *s_hint;
static lv_obj_t *s_rows[4];
static lv_font_t s_font_16;
static lv_font_t s_font_20;
static int s_battery_soc = -1;

static void apply_font(lv_obj_t *obj, const lv_font_t *font) {
    lv_obj_set_style_text_font(obj, font, LV_PART_MAIN | LV_STATE_DEFAULT);
}

static bool name_supported(const char *name) {
    if (!name) return false;
    const unsigned char *p = (const unsigned char *)name;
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

static void clear_rows(void) {
    for (size_t i = 0; i < 4; i++) {
        if (s_rows[i]) {
            lv_obj_delete(s_rows[i]);
            s_rows[i] = NULL;
        }
    }
}

static void show_list(const app_nav_t *nav) {
    lv_label_set_text(s_title, "机器人");
    lv_obj_add_flag(s_body, LV_OBJ_FLAG_HIDDEN);
    clear_rows();

    size_t count = bot_catalog_count();
    if (count == 0) {
        lv_label_set_text(s_hint, "暂无机器人\n列表尚未接入");
        lv_obj_clear_flag(s_hint, LV_OBJ_FLAG_HIDDEN);
        return;
    }

    lv_obj_add_flag(s_hint, LV_OBJ_FLAG_HIDDEN);
    size_t start = 0;
    if (nav->selected >= 4) start = nav->selected - 3;
    size_t visible = count - start;
    if (visible > 4) visible = 4;

    for (size_t i = 0; i < visible; i++) {
        size_t index = start + i;
        const bot_entry_t *bot = bot_catalog_get(index);
        s_rows[i] = lv_obj_create(s_screen);
        lv_obj_set_size(s_rows[i], 208, 42);
        lv_obj_set_pos(s_rows[i], 16, 58 + (int)i * 50);
        lv_obj_set_style_radius(s_rows[i], 12, 0);
        lv_obj_set_style_border_width(s_rows[i], 0, 0);
        lv_obj_set_style_bg_color(
            s_rows[i],
            lv_color_hex(index == nav->selected ? COLOR_CARD_SEL : COLOR_CARD),
            0);
        lv_obj_set_style_pad_all(s_rows[i], 8, 0);
        lv_obj_clear_flag(s_rows[i], LV_OBJ_FLAG_SCROLLABLE);

        lv_obj_t *label = lv_label_create(s_rows[i]);
        apply_font(label, &s_font_16);
        lv_obj_set_style_text_color(label, lv_color_hex(COLOR_TEXT), 0);
        lv_label_set_long_mode(label, LV_LABEL_LONG_CLIP);
        lv_obj_set_width(label, 188);
        if (bot && name_supported(bot->name)) {
            lv_label_set_text(label, bot->name);
        } else {
            lv_label_set_text(label, "名称暂无法显示");
        }
        lv_obj_align(label, LV_ALIGN_LEFT_MID, 4, 0);
    }

    lv_label_set_text(s_hint, "上下键切换\n确认键对话");
    lv_obj_clear_flag(s_hint, LV_OBJ_FLAG_HIDDEN);
    lv_obj_align(s_hint, LV_ALIGN_BOTTOM_MID, 0, -18);
}

static void show_chat(const app_nav_t *nav) {
    clear_rows();
    const bot_entry_t *bot = bot_catalog_get(nav->selected);
    lv_label_set_text(s_title, "对话");
    lv_obj_clear_flag(s_body, LV_OBJ_FLAG_HIDDEN);
    if (bot && name_supported(bot->name)) {
        lv_label_set_text_fmt(s_body, "%s\n语音尚未接入\n连接方式待确认", bot->name);
    } else {
        lv_label_set_text(s_body, "语音尚未接入\n连接方式待确认");
    }
    lv_label_set_text(s_hint, "长按确认返回");
    lv_obj_clear_flag(s_hint, LV_OBJ_FLAG_HIDDEN);
    lv_obj_align(s_hint, LV_ALIGN_BOTTOM_MID, 0, -18);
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
    refresh_battery_label();

    s_body = lv_label_create(s_screen);
    apply_font(s_body, &s_font_16);
    lv_obj_set_style_text_color(s_body, lv_color_hex(COLOR_TEXT), 0);
    lv_obj_set_style_text_align(s_body, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_width(s_body, 208);
    lv_obj_align(s_body, LV_ALIGN_CENTER, 0, -8);
    lv_obj_add_flag(s_body, LV_OBJ_FLAG_HIDDEN);

    s_hint = lv_label_create(s_screen);
    apply_font(s_hint, &s_font_16);
    lv_obj_set_style_text_color(s_hint, lv_color_hex(COLOR_MUTED), 0);
    lv_obj_set_style_text_align(s_hint, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_align(s_hint, LV_ALIGN_BOTTOM_MID, 0, -18);

    lv_screen_load(s_screen);
}

void app_ui_show(const app_nav_t *nav) {
    if (!nav || !s_screen) return;
    if (nav->page == APP_PAGE_CHAT) {
        show_chat(nav);
    } else {
        show_list(nav);
    }
    refresh_battery_label();
}

void app_ui_set_battery(int soc_percent) {
    s_battery_soc = soc_percent;
    refresh_battery_label();
}
