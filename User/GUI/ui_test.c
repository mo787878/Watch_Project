#include "ui_test.h"
#include "lvgl.h"

static lv_obj_t *test_label;
static uint32_t click_count = 0;

static void button_event_cb(lv_event_t *event)
{
    if (lv_event_get_code(event) == LV_EVENT_CLICKED)
    {
        click_count++;
        lv_label_set_text_fmt(
            test_label,
            "CLICK: %u",
            (unsigned int)click_count);
    }
}

void ui_test_init(void)
{
    lv_obj_t *screen = lv_obj_create(NULL);

    lv_obj_set_style_bg_color(screen, lv_color_black(), 0);

    test_label = lv_label_create(screen);
    lv_label_set_text(test_label, "LVGL READY");
    lv_obj_align(test_label, LV_ALIGN_TOP_MID, 0, 50);

    lv_obj_t *button = lv_btn_create(screen);
    lv_obj_set_size(button, 140, 60);
    lv_obj_align(button, LV_ALIGN_CENTER, 0, 20);

    lv_obj_add_event_cb(
        button,
        button_event_cb,
        LV_EVENT_CLICKED,
        NULL);

    lv_obj_t *button_label = lv_label_create(button);
    lv_label_set_text(button_label, "PRESS");
    lv_obj_center(button_label);

    lv_disp_load_scr(screen);
}