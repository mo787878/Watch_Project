#include "ui_SettingsPage.h"

#include "PageManager.h"

lv_obj_t *ui_SettingsPage = NULL;

static void time_button_event_cb(lv_event_t *event)
{
    if (lv_event_get_code(event) == LV_EVENT_CLICKED)
    {
        Page_Load(&Page_TimeSet);
    }
}

static void date_button_event_cb(lv_event_t *event)
{
    if (lv_event_get_code(event) == LV_EVENT_CLICKED)
    {
        Page_Load(&Page_DateSet);
    }
}

static void back_button_event_cb(lv_event_t *event)
{
    if (lv_event_get_code(event) == LV_EVENT_CLICKED)
    {
        Page_Back();
    }
}

static void about_button_event_cb(lv_event_t *event)
{
    if (lv_event_get_code(event) == LV_EVENT_CLICKED)
    {
        Page_Load(&Page_About);
    }
}

static lv_obj_t *create_button(
    lv_obj_t *parent,
    const char *text,
    lv_coord_t y,
    lv_event_cb_t callback)
{
    lv_obj_t *button = lv_btn_create(parent);
    lv_obj_t *label = lv_label_create(button);

    lv_obj_set_size(button, 150, 42);
    lv_obj_align(
        button,
        LV_ALIGN_CENTER,
        0,
        y);

    lv_label_set_text(label, text);
    lv_obj_center(label);

    lv_obj_add_event_cb(
        button,
        callback,
        LV_EVENT_CLICKED,
        NULL);

    return button;
}

void ui_SettingsPage_init(void)
{
    lv_obj_t *title;

    ui_SettingsPage = lv_obj_create(NULL);

    lv_obj_set_style_bg_color(
        ui_SettingsPage,
        lv_color_black(),
        0);
    lv_obj_set_style_text_color(
        ui_SettingsPage,
        lv_color_white(),
        0);

    title = lv_label_create(ui_SettingsPage);
    lv_label_set_text(title, "SETTINGS");
    lv_obj_align(
        title,
        LV_ALIGN_TOP_MID,
        0,
        25);

    create_button(
        ui_SettingsPage,
        "SET TIME",
        -75,
        time_button_event_cb);

    create_button(
        ui_SettingsPage,
        "SET DATE",
        -25,
        date_button_event_cb);

    create_button(
        ui_SettingsPage,
        "ABOUT",
        25,
        about_button_event_cb);

    create_button(
        ui_SettingsPage,
        "BACK",
        75,
        back_button_event_cb);

    lv_disp_load_scr(ui_SettingsPage);
}

void ui_SettingsPage_deinit(void)
{
    if (ui_SettingsPage != NULL)
    {
        lv_obj_del(ui_SettingsPage);
    }

    ui_SettingsPage = NULL;
}