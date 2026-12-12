#include "ui_MenuPage.h"
#include "PageManager.h"

lv_obj_t *ui_MenuPage = NULL;

static lv_obj_t *ui_MenuPageTitle = NULL;

static lv_obj_t *ui_MenuPageSettingsButton = NULL;
static lv_obj_t *ui_MenuPageSettingsLabel = NULL;

static lv_obj_t *ui_MenuPageBackButton = NULL;
static lv_obj_t *ui_MenuPageBackLabel = NULL;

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

void ui_MenuPage_init(void)
{
    ui_MenuPage = lv_obj_create(NULL);

    lv_obj_set_style_bg_color(
        ui_MenuPage,
        lv_color_black(),
        0);

    ui_MenuPageTitle = lv_label_create(ui_MenuPage);
    lv_label_set_text(ui_MenuPageTitle, "MENU");
    lv_obj_align(ui_MenuPageTitle, LV_ALIGN_TOP_MID, 0, 50);

    ui_MenuPageSettingsButton = lv_btn_create(ui_MenuPage);
    lv_obj_set_size(ui_MenuPageSettingsButton, 150, 50);
    lv_obj_align(
        ui_MenuPageSettingsButton,
        LV_ALIGN_CENTER,
        0,
        -20);

    ui_MenuPageSettingsLabel = lv_label_create(
        ui_MenuPageSettingsButton);
    lv_label_set_text(ui_MenuPageSettingsLabel, "SETTINGS");
    lv_obj_center(ui_MenuPageSettingsLabel);

    lv_obj_add_event_cb(
        ui_MenuPageSettingsButton,
        settings_button_event_cb,
        LV_EVENT_CLICKED,
        NULL);

    ui_MenuPageBackButton = lv_btn_create(ui_MenuPage);
    lv_obj_set_size(ui_MenuPageBackButton, 150, 50);
    lv_obj_align(
        ui_MenuPageBackButton,
        LV_ALIGN_CENTER,
        0,
        60);

    ui_MenuPageBackLabel = lv_label_create(
        ui_MenuPageBackButton);
    lv_label_set_text(ui_MenuPageBackLabel, "BACK");
    lv_obj_center(ui_MenuPageBackLabel);

    lv_obj_add_event_cb(
        ui_MenuPageBackButton,
        back_button_event_cb,
        LV_EVENT_CLICKED,
        NULL);

    lv_disp_load_scr(ui_MenuPage);
}

void ui_MenuPage_deinit(void)
{
    if (ui_MenuPage != NULL)
    {
        lv_obj_del(ui_MenuPage);
    }

    ui_MenuPage = NULL;
    ui_MenuPageTitle = NULL;

    ui_MenuPageSettingsButton = NULL;
    ui_MenuPageSettingsLabel = NULL;

    ui_MenuPageBackButton = NULL;
    ui_MenuPageBackLabel = NULL;
}