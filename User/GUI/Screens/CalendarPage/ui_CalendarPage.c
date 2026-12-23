#include "ui_CalendarPage.h"

#include "PageManager.h"
#include "TimeService.h"

lv_obj_t *ui_CalendarPage = NULL;

static void back_button_event_cb(lv_event_t *event)
{
    if (lv_event_get_code(event) == LV_EVENT_CLICKED)
    {
        Page_Back();
    }
}

void ui_CalendarPage_init(void)
{
    watch_time_t time = {0};
    lv_obj_t *title;
    lv_obj_t *calendar;
    lv_obj_t *back_button;
    lv_obj_t *back_label;

    if (!TimeService_Read(&time))
    {
        time.year = 2000U;
        time.month = 1U;
        time.day = 1U;
    }

    ui_CalendarPage = lv_obj_create(NULL);

    lv_obj_set_style_bg_color(
        ui_CalendarPage,
        lv_color_black(),
        0);
    lv_obj_set_style_text_color(
        ui_CalendarPage,
        lv_color_white(),
        0);
    lv_obj_clear_flag(
        ui_CalendarPage,
        LV_OBJ_FLAG_SCROLLABLE);

    title = lv_label_create(ui_CalendarPage);
    lv_label_set_text(title, "CALENDAR");
    lv_obj_align(
        title,
        LV_ALIGN_TOP_MID,
        0,
        10);

    calendar = lv_calendar_create(ui_CalendarPage);
    lv_obj_set_size(calendar, 230, 200);
    lv_obj_align(
        calendar,
        LV_ALIGN_TOP_MID,
        0,
        35);

    lv_obj_set_style_bg_color(
        calendar,
        lv_color_hex(0x202020),
        0);
    lv_obj_set_style_text_color(
        calendar,
        lv_color_white(),
        0);
    lv_obj_set_style_border_width(calendar, 0, 0);
    lv_obj_set_style_radius(calendar, 0, 0);

    lv_calendar_set_today_date(
        calendar,
        time.year,
        time.month,
        time.day);

    lv_calendar_set_showed_date(
        calendar,
        time.year,
        time.month);

    lv_calendar_header_arrow_create(calendar);

    back_button = lv_btn_create(ui_CalendarPage);
    lv_obj_set_size(back_button, 120, 36);
    lv_obj_align(
        back_button,
        LV_ALIGN_BOTTOM_MID,
        0,
        -8);

    back_label = lv_label_create(back_button);
    lv_label_set_text(back_label, "BACK");
    lv_obj_center(back_label);

    lv_obj_add_event_cb(
        back_button,
        back_button_event_cb,
        LV_EVENT_CLICKED,
        NULL);

    lv_disp_load_scr(ui_CalendarPage);
}

void ui_CalendarPage_deinit(void)
{
    if (ui_CalendarPage != NULL)
    {
        lv_obj_del(ui_CalendarPage);
    }

    ui_CalendarPage = NULL;
}