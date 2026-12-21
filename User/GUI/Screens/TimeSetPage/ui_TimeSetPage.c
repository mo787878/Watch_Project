#include "ui_TimeSetPage.h"

#include "PageManager.h"
#include "TimeService.h"

typedef enum
{
    TIME_FIELD_HOUR = 0,
    TIME_FIELD_MINUTE,
    TIME_FIELD_SECOND
} time_field_t;

typedef struct
{
    time_field_t field;
    int8_t delta;
} time_adjust_t;

lv_obj_t *ui_TimeSetPage = NULL;

static lv_obj_t *ui_TimeSetPageValueLabel = NULL;
static lv_obj_t *ui_TimeSetPageStatusLabel = NULL;

static watch_time_t edit_time;
static bool edit_time_valid = false;

static time_adjust_t time_adjust_actions[6] = {
    {.field = TIME_FIELD_HOUR, .delta = -1},
    {.field = TIME_FIELD_HOUR, .delta = 1},
    {.field = TIME_FIELD_MINUTE, .delta = -1},
    {.field = TIME_FIELD_MINUTE, .delta = 1},
    {.field = TIME_FIELD_SECOND, .delta = -1},
    {.field = TIME_FIELD_SECOND, .delta = 1}};

static lv_obj_t *create_button(
    lv_obj_t *parent,
    const char *text,
    lv_coord_t x,
    lv_coord_t y,
    lv_coord_t width,
    lv_coord_t height,
    lv_align_t align,
    lv_event_cb_t callback,
    void *user_data)
{
    lv_obj_t *button = lv_btn_create(parent);
    lv_obj_t *label;

    lv_obj_set_size(button, width, height);
    lv_obj_align(button, align, x, y);

    label = lv_label_create(button);
    lv_label_set_text(label, text);
    lv_obj_center(label);

    lv_obj_add_event_cb(
        button,
        callback,
        LV_EVENT_CLICKED,
        user_data);

    return button;
}

static void update_value_label(void)
{
    lv_label_set_text_fmt(
        ui_TimeSetPageValueLabel,
        "%02u:%02u:%02u",
        (unsigned int)edit_time.hours,
        (unsigned int)edit_time.minutes,
        (unsigned int)edit_time.seconds);
}

static void adjust_event_cb(lv_event_t *event)
{
    time_adjust_t *action =
        lv_event_get_user_data(event);

    if (action == NULL)
    {
        return;
    }

    if (action->field == TIME_FIELD_HOUR)
    {
        edit_time.hours = (uint8_t)(((int)edit_time.hours +
                                     action->delta + 24) %
                                    24);
    }
    else if (action->field == TIME_FIELD_MINUTE)
    {
        edit_time.minutes = (uint8_t)(((int)edit_time.minutes +
                                       action->delta + 60) %
                                      60);
    }
    else
    {
        edit_time.seconds = (uint8_t)(((int)edit_time.seconds +
                                       action->delta + 60) %
                                      60);
    }

    lv_label_set_text(ui_TimeSetPageStatusLabel, "");
    update_value_label();
}

static void save_event_cb(lv_event_t *event)
{
    (void)event;

    if (!edit_time_valid)
    {
        lv_label_set_text(
            ui_TimeSetPageStatusLabel,
            "RTC READ FAILED");
        return;
    }

    if (TimeService_SetTime(
            edit_time.hours,
            edit_time.minutes,
            edit_time.seconds))
    {
        Page_Back();
    }
    else
    {
        lv_label_set_text(
            ui_TimeSetPageStatusLabel,
            "SAVE FAILED");
    }
}

static void back_event_cb(lv_event_t *event)
{
    (void)event;
    Page_Back();
}

static void create_adjust_row(
    lv_obj_t *page,
    const char *name,
    lv_coord_t y,
    time_adjust_t *minus_action,
    time_adjust_t *plus_action)
{
    lv_obj_t *label = lv_label_create(page);

    lv_label_set_text(label, name);
    lv_obj_align(
        label,
        LV_ALIGN_TOP_LEFT,
        22,
        y + 7);

    create_button(
        page,
        "-",
        90,
        y,
        46,
        36,
        LV_ALIGN_TOP_LEFT,
        adjust_event_cb,
        minus_action);

    create_button(
        page,
        "+",
        150,
        y,
        46,
        36,
        LV_ALIGN_TOP_LEFT,
        adjust_event_cb,
        plus_action);
}

void ui_TimeSetPage_init(void)
{
    ui_TimeSetPage = lv_obj_create(NULL);

    lv_obj_set_style_bg_color(
        ui_TimeSetPage,
        lv_color_black(),
        0);
    lv_obj_set_style_text_color(
        ui_TimeSetPage,
        lv_color_white(),
        0);

    lv_obj_t *title = lv_label_create(ui_TimeSetPage);
    lv_label_set_text(title, "SET TIME");
    lv_obj_align(
        title,
        LV_ALIGN_TOP_MID,
        0,
        15);

    ui_TimeSetPageValueLabel =
        lv_label_create(ui_TimeSetPage);
    lv_obj_align(
        ui_TimeSetPageValueLabel,
        LV_ALIGN_TOP_MID,
        0,
        50);

    edit_time_valid =
        TimeService_Read(&edit_time);

    if (!edit_time_valid)
    {
        edit_time.hours = 0;
        edit_time.minutes = 0;
        edit_time.seconds = 0;
    }

    update_value_label();

    create_adjust_row(
        ui_TimeSetPage,
        "HOUR",
        90,
        &time_adjust_actions[0],
        &time_adjust_actions[1]);

    create_adjust_row(
        ui_TimeSetPage,
        "MINUTE",
        130,
        &time_adjust_actions[2],
        &time_adjust_actions[3]);

    create_adjust_row(
        ui_TimeSetPage,
        "SECOND",
        170,
        &time_adjust_actions[4],
        &time_adjust_actions[5]);

    ui_TimeSetPageStatusLabel =
        lv_label_create(ui_TimeSetPage);
    lv_label_set_text(
        ui_TimeSetPageStatusLabel,
        edit_time_valid ? "" : "RTC READ FAILED");
    lv_obj_align(
        ui_TimeSetPageStatusLabel,
        LV_ALIGN_BOTTOM_MID,
        0,
        -62);

    create_button(
        ui_TimeSetPage,
        "SAVE",
        -50,
        -14,
        85,
        40,
        LV_ALIGN_BOTTOM_MID,
        save_event_cb,
        NULL);

    create_button(
        ui_TimeSetPage,
        "BACK",
        50,
        -14,
        85,
        40,
        LV_ALIGN_BOTTOM_MID,
        back_event_cb,
        NULL);

    lv_disp_load_scr(ui_TimeSetPage);
}

void ui_TimeSetPage_deinit(void)
{
    if (ui_TimeSetPage != NULL)
    {
        lv_obj_del(ui_TimeSetPage);
    }

    ui_TimeSetPage = NULL;
    ui_TimeSetPageValueLabel = NULL;
    ui_TimeSetPageStatusLabel = NULL;
    edit_time_valid = false;
}