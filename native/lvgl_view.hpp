#pragma once

#include <lvgl.h>
#include <cstdio>
#include <cstring>

namespace wristnav::sim::ui {
inline void scrollable(lv_obj_t* obj, bool enable) {
#if LV_VERSION_CHECK(9, 6, 0)
    lv_obj_set_scrollable(obj, enable);
#else
    if (enable) lv_obj_add_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
    else lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
#endif
}

inline void clickable(lv_obj_t* obj, bool enable) {
#if LV_VERSION_CHECK(9, 6, 0)
    lv_obj_set_clickable(obj, enable);
#else
    if (enable) lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
    else lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE);
#endif
}

inline void hidden(lv_obj_t* obj, bool enable) {
#if LV_VERSION_CHECK(9, 6, 0)
    lv_obj_set_hidden(obj, enable);
#else
    if (enable) lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
    else lv_obj_remove_flag(obj, LV_OBJ_FLAG_HIDDEN);
#endif
}

inline lv_obj_t* panel(lv_obj_t* parent, int x, int y, int w, int h, unsigned color, int radius = 0) {
    auto* obj = lv_obj_create(parent);
    lv_obj_remove_style_all(obj);
    scrollable(obj, false);
    clickable(obj, false);
    lv_obj_set_pos(obj, x, y);
    lv_obj_set_size(obj, w, h);
    lv_obj_set_style_radius(obj, radius, 0);
    lv_obj_set_style_bg_color(obj, lv_color_hex(color), 0);
    lv_obj_set_style_bg_opa(obj, LV_OPA_COVER, 0);
    return obj;
}

inline void paint(lv_obj_t* obj, unsigned color) {
    if (lv_obj_get_style_bg_color(obj, LV_PART_MAIN).red != lv_color_hex(color).red
        || lv_obj_get_style_bg_color(obj, LV_PART_MAIN).green != lv_color_hex(color).green
        || lv_obj_get_style_bg_color(obj, LV_PART_MAIN).blue != lv_color_hex(color).blue) {
        lv_obj_set_style_bg_color(obj, lv_color_hex(color), 0);
    }
}

inline void tint(lv_obj_t* obj, unsigned color) {
    lv_obj_set_style_text_color(obj, lv_color_hex(color), 0);
}

inline void text(lv_obj_t* obj, const char* value) {
    if (std::strcmp(lv_label_get_text(obj), value) != 0) lv_label_set_text(obj, value);
}

inline lv_obj_t* label(lv_obj_t* parent, const lv_font_t* font, const char* value,
                int x, int y, int w, unsigned color, bool center = false) {
    auto* obj = lv_label_create(parent);
    lv_obj_set_style_text_font(obj, font, 0);
    tint(obj, color);
    lv_obj_set_pos(obj, x, y);
    lv_obj_set_width(obj, w);
    lv_obj_set_style_text_align(obj, center ? LV_TEXT_ALIGN_CENTER : LV_TEXT_ALIGN_LEFT, 0);
    lv_label_set_text(obj, value);
    return obj;
}
inline void date_text(char* buffer, unsigned minute) {
    std::snprintf(buffer, 16, "%02u:%02u", (minute / 60) % 24, minute % 60);
}

}  // namespace wristnav::sim::ui
