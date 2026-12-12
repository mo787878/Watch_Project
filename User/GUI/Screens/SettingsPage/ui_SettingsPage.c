#include "ui_SettingsPage.h"
#include "PageManager.h"

lv_obj_t *ui_SettingsPage = NULL;

static lv_obj_t *ui_SettingsPageTitle = NULL;
static lv_obj_t *ui_SettingsPageBackButton = NULL;
static lv_obj_t *ui_SettingsPageBackLabel = NULL;

static void back_button_event_cb(lv_event_t *event)
{
    if (lv_event_get_code(event) == LV_EVENT_CLICKED)
    {
        Page_Back();
    }
}

void ui_SettingsPage_init(void)
{
    ui_SettingsPage = lv_obj_create(NULL);

    lv_obj_set_style_bg_color(
        ui_SettingsPage,
        lv_color_black(),
        0);

    ui_SettingsPageTitle = lv_label_create(
        ui_SettingsPage);
    lv_label_set_text(ui_SettingsPageTitle, "SETTINGS");
    lv_obj_align(
        ui_SettingsPageTitle,
        LV_ALIGN_TOP_MID,
        0,
        50);

    ui_SettingsPageBackButton = lv_btn_create(
        ui_SettingsPage);
    lv_obj_set_size(
        ui_SettingsPageBackButton,
        140,
        60);
    lv_obj_align(
        ui_SettingsPageBackButton,
        LV_ALIGN_CENTER,
        0,
        20);

    ui_SettingsPageBackLabel = lv_label_create(
        ui_SettingsPageBackButton);
    lv_label_set_text(
        ui_SettingsPageBackLabel,
        "BACK");
    lv_obj_center(ui_SettingsPageBackLabel);

    lv_obj_add_event_cb(
        ui_SettingsPageBackButton,
        back_button_event_cb,
        LV_EVENT_CLICKED,
        NULL);

    lv_disp_load_scr(ui_SettingsPage);
}

void ui_SettingsPage_deinit(void)
{
    if (ui_SettingsPage != NULL)
    {
        lv_obj_del(ui_SettingsPage);
    }

    ui_SettingsPage = NULL;
    ui_SettingsPageTitle = NULL;
    ui_SettingsPageBackButton = NULL;
    ui_SettingsPageBackLabel = NULL;
}