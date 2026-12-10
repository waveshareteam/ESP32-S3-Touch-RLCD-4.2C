/*
 * SPDX-FileCopyrightText: 2023-2025 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Adapted from ESP32-C5-Touch-LCD-2.8/08_bookesia.
 * Brookesia touch application for a 400x300 three-color display.
 */
#include "DrawingBoard.hpp"
#include "bsp/touch.h"
#include "rlcd_app_header.h"
#include "src/misc/cache/instance/lv_image_cache.h"

#include <new>

LV_IMAGE_DECLARE(image_draw);

namespace {

constexpr char kAppName[] = "Drawing";
constexpr int32_t kWidth = 400;
constexpr int32_t kHeight = 300;
constexpr int32_t kTargetSize = 41;
constexpr int32_t kTrailWidth = 4;
constexpr uint8_t kMaxContacts = 2;
constexpr uint32_t kRefreshMs = 20;

struct TouchTrack {
    lv_obj_t *target;
    lv_obj_t *readout;
    lv_point_t position;
    bool active;
};

lv_timer_t *s_timer = nullptr;
lv_obj_t *s_canvas = nullptr;
TouchTrack s_tracks[kMaxContacts]{};

void release_track(uint8_t id)
{
    TouchTrack &track = s_tracks[id];
    if (!track.active) return;
    lv_obj_add_flag(track.target, LV_OBJ_FLAG_HIDDEN);
    lv_label_set_text_fmt(track.readout, "ID %u   --", static_cast<unsigned>(id));
    track.active = false;
}

void update_contacts(lv_timer_t *)
{
    esp_lcd_touch_point_data_t contacts[kMaxContacts];
    const uint8_t count = bsp_touch_get_contacts(contacts, kMaxContacts);
    const esp_lcd_touch_point_data_t *by_id[kMaxContacts]{};
    for (uint8_t i = 0; i < count; ++i) {
        const uint8_t id = contacts[i].track_id;
        if (id < kMaxContacts) by_id[id] = &contacts[i];
    }

    lv_layer_t layer;
    bool drawing = false;
    for (uint8_t id = 0; id < kMaxContacts; ++id) {
        const auto *contact = by_id[id];
        if (contact == nullptr) {
            release_track(id);
            continue;
        }

        TouchTrack &track = s_tracks[id];
        const lv_point_t point{contact->x, contact->y};
        if (track.active && track.position.x == point.x && track.position.y == point.y) {
            continue;
        }
        if (track.active) {
            if (!drawing) {
                lv_canvas_init_layer(s_canvas, &layer);
                drawing = true;
            }
            lv_draw_line_dsc_t line;
            lv_draw_line_dsc_init(&line);
            line.color = id == 0 ? lv_color_black() : rlcd_ui_accent();
            line.width = kTrailWidth;
            line.round_start = true;
            line.round_end = true;
            line.p1.x = track.position.x;
            line.p1.y = track.position.y;
            line.p2.x = point.x;
            line.p2.y = point.y;
            lv_draw_line(&layer, &line);
        }
        lv_obj_set_pos(track.target, point.x - kTargetSize / 2, point.y - kTargetSize / 2);
        lv_obj_remove_flag(track.target, LV_OBJ_FLAG_HIDDEN);
        lv_label_set_text_fmt(track.readout, "ID %u   %u, %u", static_cast<unsigned>(id),
                              static_cast<unsigned>(contact->x), static_cast<unsigned>(contact->y));
        track.position = point;
        track.active = true;
    }
    if (drawing) {
        lv_canvas_finish_layer(s_canvas, &layer);
        lv_image_cache_drop(lv_canvas_get_draw_buf(s_canvas));
    }
}

void stop_updates()
{
    if (s_timer != nullptr) {
        lv_timer_delete(s_timer);
        s_timer = nullptr;
    }
}

void panel_deleted(lv_event_t *)
{
    stop_updates();
    for (auto &track : s_tracks) track = {};
}

void canvas_deleted(lv_event_t *event)
{
    auto *buffer = static_cast<lv_draw_buf_t *>(lv_event_get_user_data(event));
    lv_image_cache_drop(buffer);
    lv_draw_buf_destroy(buffer);
    s_canvas = nullptr;
}

bool create_canvas(lv_obj_t *panel)
{
    lv_draw_buf_t *buffer = lv_draw_buf_create(kWidth, kHeight, LV_COLOR_FORMAT_RGB565, 0);
    if (buffer == nullptr) {
        return false;
    }

    s_canvas = lv_canvas_create(panel);
    if (s_canvas == nullptr) {
        lv_draw_buf_destroy(buffer);
        return false;
    }
    lv_obj_remove_style_all(s_canvas);
    lv_obj_remove_flag(s_canvas, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_remove_flag(s_canvas, LV_OBJ_FLAG_SCROLLABLE);
    lv_canvas_set_draw_buf(s_canvas, buffer);
    lv_obj_set_pos(s_canvas, 0, 0);
    lv_canvas_fill_bg(s_canvas, lv_color_white(), LV_OPA_COVER);
    lv_obj_add_event_cb(s_canvas, canvas_deleted, LV_EVENT_DELETE, buffer);
    return true;
}

lv_obj_t *create_target_part(lv_obj_t *parent, int32_t width, int32_t height)
{
    lv_obj_t *obj = lv_obj_create(parent);
    lv_obj_remove_style_all(obj);
    lv_obj_set_size(obj, width, height);
    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
    return obj;
}

void create_track(lv_obj_t *panel, uint8_t id)
{
    TouchTrack &track = s_tracks[id];
    track.target = create_target_part(panel, kTargetSize, kTargetSize);
    lv_obj_add_flag(track.target, LV_OBJ_FLAG_HIDDEN);
    lv_obj_t *ring = create_target_part(track.target, 27, 27);
    lv_obj_center(ring);
    lv_obj_set_style_radius(ring, LV_RADIUS_CIRCLE, LV_PART_MAIN);
    lv_obj_set_style_border_color(ring, rlcd_ui_accent(), LV_PART_MAIN);
    lv_obj_set_style_border_width(ring, 2, LV_PART_MAIN);
    lv_obj_t *const guides[] = {create_target_part(track.target, kTargetSize, 3),
                                create_target_part(track.target, 3, kTargetSize)};
    for (lv_obj_t *guide : guides) {
        lv_obj_center(guide);
        lv_obj_set_style_bg_color(guide, rlcd_ui_accent(), LV_PART_MAIN);
        lv_obj_set_style_bg_opa(guide, LV_OPA_COVER, LV_PART_MAIN);
    }

    track.readout = lv_label_create(panel);
    lv_obj_set_size(track.readout, 110, 19);
    lv_obj_set_style_text_align(track.readout, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_text_font(track.readout, &lv_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_style_text_color(track.readout, lv_color_black(), LV_PART_MAIN);
    lv_label_set_text_fmt(track.readout, "ID %u   --", static_cast<unsigned>(id));
    lv_obj_align(track.readout, LV_ALIGN_TOP_MID, id == 0 ? -55 : 55, RLCD_APP_HEADER_HEIGHT + 5);
}

void create_back_button(lv_obj_t *panel, lv_event_cb_t callback, void *user_data)
{
    lv_obj_t *button = lv_button_create(panel);
    lv_obj_set_size(button, 68, 32);
    lv_obj_align(button, LV_ALIGN_TOP_LEFT, 6, 8);
    lv_obj_set_style_bg_color(button, lv_color_white(), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(button, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_color(button, lv_color_black(), LV_PART_MAIN);
    lv_obj_set_style_border_width(button, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(button, 4, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(button, 0, LV_PART_MAIN);
    lv_obj_set_style_text_color(button, lv_color_black(), LV_PART_MAIN);
    lv_obj_set_style_bg_color(button, lv_color_black(), LV_STATE_PRESSED);
    lv_obj_set_style_text_color(button, lv_color_white(), LV_STATE_PRESSED);
    lv_obj_remove_flag(button, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_remove_flag(button, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_obj_add_event_cb(button, callback, LV_EVENT_CLICKED, user_data);
    lv_obj_t *label = lv_label_create(button);
    lv_label_set_text(label, "Back");
    lv_obj_center(label);
}

} // namespace

namespace esp_brookesia::apps {

DrawingBoard *DrawingBoard::_instance = nullptr;

DrawingBoard *DrawingBoard::requestInstance(bool use_status_bar, bool use_navigation_bar)
{
    if (_instance == nullptr) {
        _instance = new (std::nothrow) DrawingBoard(use_status_bar, use_navigation_bar);
    }
    return _instance;
}

DrawingBoard::DrawingBoard(bool use_status_bar, bool use_navigation_bar)
    : App(kAppName, &image_draw, true, use_status_bar, use_navigation_bar)
{
}

DrawingBoard::~DrawingBoard()
{
    _instance = nullptr;
}

bool DrawingBoard::run()
{
    const lv_area_t area = getVisualArea();
    if (lv_area_get_width(&area) != kWidth || lv_area_get_height(&area) != kHeight) {
        return false;
    }
    lv_obj_t *screen = lv_screen_active();
    lv_obj_set_style_bg_color(screen, lv_color_white(), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_remove_flag(screen, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t *panel = lv_obj_create(screen);
    lv_obj_remove_style_all(panel);
    lv_obj_set_size(panel, kWidth, kHeight);
    lv_obj_set_pos(panel, area.x1, area.y1);
    lv_obj_add_flag(panel, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(panel, LV_OBJ_FLAG_PRESS_LOCK);
    lv_obj_remove_flag(panel, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_remove_flag(panel, LV_OBJ_FLAG_SCROLL_CHAIN);
    lv_obj_add_event_cb(panel, panel_deleted, LV_EVENT_DELETE, nullptr);
    if (!create_canvas(panel)) {
        lv_obj_delete(panel);
        return false;
    }

    lv_obj_t *header = create_target_part(panel, kWidth, RLCD_APP_HEADER_HEIGHT);
    lv_obj_t *title = lv_label_create(header);
    lv_label_set_text(title, kAppName);
    lv_obj_set_style_text_font(title, &lv_font_montserrat_20, LV_PART_MAIN);
    lv_obj_set_style_text_color(title, lv_color_black(), LV_PART_MAIN);
    lv_obj_set_style_bg_color(title, lv_color_white(), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(title, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_center(title);
    for (uint8_t id = 0; id < kMaxContacts; ++id) create_track(panel, id);
    for (auto &track : s_tracks) lv_obj_move_foreground(track.target);

    create_back_button(panel, back_event_cb, this);

    s_timer = lv_timer_create(update_contacts, kRefreshMs, nullptr);
    if (s_timer == nullptr) {
        lv_obj_delete(panel);
        return false;
    }
    return true;
}

void DrawingBoard::back_event_cb(lv_event_t *event)
{
    auto *app = static_cast<DrawingBoard *>(lv_event_get_user_data(event));
    app->back();
}

bool DrawingBoard::back()
{
    return notifyCoreClosed();
}

bool DrawingBoard::close()
{
    stop_updates();
    return true;
}

bool DrawingBoard::init() { return true; }
bool DrawingBoard::deinit() { return true; }

bool DrawingBoard::pause()
{
    if (s_timer != nullptr) lv_timer_pause(s_timer);
    for (uint8_t id = 0; id < kMaxContacts; ++id) release_track(id);
    return true;
}

bool DrawingBoard::resume()
{
    if (s_timer != nullptr) lv_timer_resume(s_timer);
    return true;
}

} // namespace esp_brookesia::apps
