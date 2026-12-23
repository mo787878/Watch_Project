#include "ui_MenuPage.h"
#include "PageManager.h"

lv_obj_t *ui_MenuPage = NULL;

static void calendar_button_event_cb(lv_event_t *event)
{
    if (lv_event_get_code(event) == LV_EVENT_CLICKED)
    {
        Page_Load(&Page_Calendar);
    }
}

static void timer_button_event_cb(lv_event_t *event)
{
    if (lv_event_get_code(event) == LV_EVENT_CLICKED)
    {
        Page_Load(&Page_Timer);
    }
}

static void calculator_button_event_cb(lv_event_t *event)
{
    if (lv_event_get_code(event) == LV_EVENT_CLICKED)
    {
        Page_Load(&Page_Calculator);
    }
}

static void game2048_button_event_cb(lv_event_t *event)
{
    if (lv_event_get_code(event) == LV_EVENT_CLICKED)
    {
        Page_Load(&Page_Game2048);
    }
}

static void settings_button_event_cb(lv_event_t *event)
{
    if (lv_event_get_code(event) == LV_EVENT_CLICKED)
    {
        Page_Load(&Page_Settings);
    }
}

static void back_button_event_cb(lv_event_t *event)
{
    if (lv_event_get_code(event) == LV_EVENT_CLICKED)
    {
        Page_Back();
    }
}

static lv_obj_t *create_menu_button(
    lv_obj_t *parent,
    const char *text,
    lv_coord_t x,
    lv_coord_t y,
    lv_coord_t width,
    lv_coord_t height,
    lv_event_cb_t callback)
{
    lv_obj_t *button = lv_btn_create(parent);
    lv_obj_t *label = lv_label_create(button);

    lv_obj_set_size(button, width, height);
    lv_obj_align(
        button,
        LV_ALIGN_CENTER,
        x,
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

void ui_MenuPage_init(void)
{
    lv_obj_t *title;

    ui_MenuPage = lv_obj_create(NULL);

    lv_obj_set_style_bg_color(
        ui_MenuPage,
        lv_color_black(),
        0);
    lv_obj_set_style_text_color(
        ui_MenuPage,
        lv_color_white(),
        0);
    lv_obj_clear_flag(
        ui_MenuPage,
        LV_OBJ_FLAG_SCROLLABLE);

    title = lv_label_create(ui_MenuPage);
    lv_label_set_text(title, "MENU");
    lv_obj_align(
        title,
        LV_ALIGN_TOP_MID,
        0,
        20);

    create_menu_button(
        ui_MenuPage,
        "CALENDAR",
        -57,
        -55,
        106,
        48,
        calendar_button_event_cb);

    create_menu_button(
        ui_MenuPage,
        "TIMER",
        57,
        -55,
        106,
        48,
        timer_button_event_cb);

    create_menu_button(
        ui_MenuPage,
        "CALCULATOR",
        -57,
        5,
        106,
        48,
        calculator_button_event_cb);

    create_menu_button(
        ui_MenuPage,
        "2048",
        57,
        5,
        106,
        48,
        game2048_button_event_cb);

    create_menu_button(
        ui_MenuPage,
        "SETTINGS",
        -57,
        65,
        106,
        44,
        settings_button_event_cb);

    create_menu_button(
        ui_MenuPage,
        "BACK",
        57,
        65,
        106,
        44,
        back_button_event_cb);

    lv_disp_load_scr(ui_MenuPage);
}

void ui_MenuPage_deinit(void)
{
    if (ui_MenuPage != NULL)
    {
        lv_obj_del(ui_MenuPage);
    }

    ui_MenuPage = NULL;
}