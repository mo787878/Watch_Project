#include "ui_DateSetPage.h"

#include "PageManager.h"
#include "TimeService.h"

typedef enum
{
    DATE_FIELD_YEAR = 0,
    DATE_FIELD_MONTH,
    DATE_FIELD_DAY
} date_field_t;

typedef struct
{
    date_field_t field;
    int8_t delta;
} date_adjust_t;

lv_obj_t *ui_DateSetPage = NULL;

static lv_obj_t *ui_DateSetPageValueLabel = NULL;
static lv_obj_t *ui_DateSetPageStatusLabel = NULL;

static watch_time_t edit_date;
static bool edit_date_valid = false;

static date_adjust_t date_adjust_actions[6] = {
    {.field = DATE_FIELD_YEAR, .delta = -1},
    {.field = DATE_FIELD_YEAR, .delta = 1},
    {.field = DATE_FIELD_MONTH, .delta = -1},
    {.field = DATE_FIELD_MONTH, .delta = 1},
    {.field = DATE_FIELD_DAY, .delta = -1},
    {.field = DATE_FIELD_DAY, .delta = 1}};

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

static void update_date_label(void)
{
    lv_label_set_text_fmt(
        ui_DateSetPageValueLabel,
        "%04u-%02u-%02u",
        (unsigned int)edit_date.year,
        (unsigned int)edit_date.month,
        (unsigned int)edit_date.day);
}

static uint8_t get_max_day(void)
{
    return TimeService_DaysInMonth(
        edit_date.year,
        edit_date.month);
}

static void adjust_date_event_cb(lv_event_t *event)
{
    date_adjust_t *action =
        lv_event_get_user_data(event);
    uint8_t max_day;

    if (action == NULL)
    {
        return;
    }

    if (action->field == DATE_FIELD_YEAR)
    {
        edit_date.year = (uint16_t)(((int)edit_date.year +
                                     action->delta + 100) %
                                        100 +
                                    2000);
    }
    else if (action->field == DATE_FIELD_MONTH)
    {
        edit_date.month = (uint8_t)(((int)edit_date.month +
                                     action->delta + 12) %
                                        12 +
                                    1);
    }
    else
    {
        max_day = get_max_day();

        edit_date.day = (uint8_t)(((int)edit_date.day - 1 +
                                   action->delta + max_day) %
                                      max_day +
                                  1);
    }

    max_day = get_max_day();

    if (edit_date.day > max_day)
    {
        edit_date.day = max_day;
    }

    lv_label_set_text(
        ui_DateSetPageStatusLabel,
        "");
    update_date_label();
}

static void save_event_cb(lv_event_t *event)
{
    (void)event;

    if (!edit_date_valid)
    {
        lv_label_set_text(
            ui_DateSetPageStatusLabel,
            "RTC READ FAILED");
        return;
    }

    if (TimeService_SetDate(
            edit_date.year,
            edit_date.month,
            edit_date.day))
    {
        Page_Back();
    }
    else
    {
        lv_label_set_text(
            ui_DateSetPageStatusLabel,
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
    date_adjust_t *minus_action,
    date_adjust_t *plus_action)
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
        adjust_date_event_cb,
        minus_action);

    create_button(
        page,
        "+",
        150,
        y,
        46,
        36,
        LV_ALIGN_TOP_LEFT,
        adjust_date_event_cb,
        plus_action);
}

void ui_DateSetPage_init(void)
{
    ui_DateSetPage = lv_obj_create(NULL);

    lv_obj_set_style_bg_color(
        ui_DateSetPage,
        lv_color_black(),
        0);
    lv_obj_set_style_text_color(
        ui_DateSetPage,
        lv_color_white(),
        0);

    lv_obj_t *title = lv_label_create(ui_DateSetPage);
    lv_label_set_text(title, "SET DATE");
    lv_obj_align(
        title,
        LV_ALIGN_TOP_MID,
        0,
        15);

    ui_DateSetPageValueLabel =
        lv_label_create(ui_DateSetPage);
    lv_obj_align(
        ui_DateSetPageValueLabel,
        LV_ALIGN_TOP_MID,
        0,
        50);

    edit_date_valid =
        TimeService_Read(&edit_date);

    if (!edit_date_valid)
    {
        edit_date.year = 2000U;
        edit_date.month = 1U;
        edit_date.day = 1U;
    }

    if (edit_date.year < 2000U ||
        edit_date.year > 2099U)
    {
        edit_date.year = 2000U;
    }

    if (edit_date.day >
        TimeService_DaysInMonth(
            edit_date.year,
            edit_date.month))
    {
        edit_date.day =
            TimeService_DaysInMonth(
                edit_date.year,
                edit_date.month);
    }

    update_date_label();

    create_adjust_row(
        ui_DateSetPage,
        "YEAR",
        90,
        &date_adjust_actions[0],
        &date_adjust_actions[1]);

    create_adjust_row(
        ui_DateSetPage,
        "MONTH",
        130,
        &date_adjust_actions[2],
        &date_adjust_actions[3]);

    create_adjust_row(
        ui_DateSetPage,
        "DAY",
        170,
        &date_adjust_actions[4],
        &date_adjust_actions[5]);

    ui_DateSetPageStatusLabel =
        lv_label_create(ui_DateSetPage);
    lv_label_set_text(
        ui_DateSetPageStatusLabel,
        edit_date_valid ? "" : "RTC READ FAILED");
    lv_obj_align(
        ui_DateSetPageStatusLabel,
        LV_ALIGN_BOTTOM_MID,
        0,
        -62);

    create_button(
        ui_DateSetPage,
        "SAVE",
        -50,
        -14,
        85,
        40,
        LV_ALIGN_BOTTOM_MID,
        save_event_cb,
        NULL);

    create_button(
        ui_DateSetPage,
        "BACK",
        50,
        -14,
        85,
        40,
        LV_ALIGN_BOTTOM_MID,
        back_event_cb,
        NULL);

    lv_disp_load_scr(ui_DateSetPage);
}

void ui_DateSetPage_deinit(void)
{
    if (ui_DateSetPage != NULL)
    {
        lv_obj_del(ui_DateSetPage);
    }

    ui_DateSetPage = NULL;
    ui_DateSetPageValueLabel = NULL;
    ui_DateSetPageStatusLabel = NULL;
    edit_date_valid = false;
}