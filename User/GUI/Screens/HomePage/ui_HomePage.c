#include "ui_HomePage.h"
#include "PageManager.h"

lv_obj_t *ui_HomePage = NULL;

static lv_obj_t *ui_HomePageTitle = NULL;
static lv_obj_t *ui_HomePageMenuButton = NULL;
static lv_obj_t *ui_HomePageMenuLabel = NULL;

void menu_button_event_cb(lv_event_t *event)
{
    if (lv_event_get_code(event) == LV_EVENT_CLICKED)
    {
        Page_Load(&Page_Menu);
    }
}

void ui_HomePage_init(void)
{
    // Create the Home Page object
    ui_HomePage = lv_obj_create(NULL);

    lv_obj_set_style_bg_color(
        ui_HomePage,
        lv_color_black(),
        0);

    ui_HomePageTitle = lv_label_create(ui_HomePage);
    lv_label_set_text(ui_HomePageTitle, "Home Page");
    lv_obj_align(ui_HomePageTitle, LV_ALIGN_TOP_MID, 0, 50);

    ui_HomePageMenuButton = lv_btn_create(ui_HomePage);
    lv_obj_set_size(ui_HomePageMenuButton, 140, 60);
    lv_obj_align(
        ui_HomePageMenuButton,
        LV_ALIGN_CENTER,
        0,
        20);

    ui_HomePageMenuLabel = lv_label_create(
        ui_HomePageMenuButton);
    lv_label_set_text(ui_HomePageMenuLabel, "MENU");
    lv_obj_center(ui_HomePageMenuLabel);

    lv_obj_add_event_cb(
        ui_HomePageMenuButton,
        menu_button_event_cb,
        LV_EVENT_CLICKED,
        NULL);

    lv_disp_load_scr(ui_HomePage);
}
void ui_HomePage_deinit(void)
{
    if (ui_HomePage != NULL)
    {
        lv_obj_del(ui_HomePage);
    }

    ui_HomePage = NULL;
    ui_HomePageTitle = NULL;
    ui_HomePageMenuButton = NULL;
    ui_HomePageMenuLabel = NULL;
}