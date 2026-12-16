#include "ui_HomePage.h"
#include "PageManager.h"
#include "TimeService.h"

lv_obj_t *ui_HomePage = NULL;

static lv_obj_t *ui_HomePageTitle = NULL;
static lv_obj_t *ui_HomePageMenuButton = NULL;
static lv_obj_t *ui_HomePageMenuLabel = NULL;

static lv_obj_t *ui_HomePageTimeLabel = NULL;
static lv_obj_t *ui_HomePageDateLabel = NULL;
static lv_timer_t *ui_HomePageClockTimer = NULL;

static void ui_HomePage_update_clock(void);
static void ui_HomePage_clock_timer_cb(lv_timer_t *timer);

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

    ui_HomePageTimeLabel = lv_label_create(ui_HomePage);
    lv_label_set_text(ui_HomePageTimeLabel, "--:--:--");
    lv_obj_align(
        ui_HomePageTimeLabel,
        LV_ALIGN_TOP_MID,
        0,
        95);

    ui_HomePageDateLabel = lv_label_create(ui_HomePage);
    lv_label_set_text(ui_HomePageDateLabel, "----.--.--");
    lv_obj_align(
        ui_HomePageDateLabel,
        LV_ALIGN_TOP_MID,
        0,
        125);

    ui_HomePage_update_clock();

    ui_HomePageClockTimer = lv_timer_create(
        ui_HomePage_clock_timer_cb,
        1000,
        NULL);

    ui_HomePageMenuButton = lv_btn_create(ui_HomePage);
    lv_obj_set_size(ui_HomePageMenuButton, 140, 60);
    lv_obj_align(
        ui_HomePageMenuButton,
        LV_ALIGN_CENTER,
        0,
        65);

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
    if (ui_HomePageClockTimer != NULL)
    {
        lv_timer_del(ui_HomePageClockTimer);
        ui_HomePageClockTimer = NULL;
    }

    if (ui_HomePage != NULL)
    {
        lv_obj_del(ui_HomePage);
    }

    ui_HomePage = NULL;
    ui_HomePageTitle = NULL;
    ui_HomePageMenuButton = NULL;
    ui_HomePageMenuLabel = NULL;
}

static void ui_HomePage_update_clock(void)
{
    watch_time_t time;

    if (!TimeService_Read(&time))
    {
        lv_label_set_text(
            ui_HomePageTimeLabel,
            "--:--:--");
        lv_label_set_text(
            ui_HomePageDateLabel,
            "RTC ERROR");
        return;
    }

    lv_label_set_text_fmt(
        ui_HomePageTimeLabel,
        "%02u:%02u:%02u",
        (unsigned int)time.hours,
        (unsigned int)time.minutes,
        (unsigned int)time.seconds);

    lv_label_set_text_fmt(
        ui_HomePageDateLabel,
        "%04u-%02u-%02u",
        (unsigned int)time.year,
        (unsigned int)time.month,
        (unsigned int)time.day);
}

static void ui_HomePage_clock_timer_cb(lv_timer_t *timer)
{
    (void)timer;
    ui_HomePage_update_clock();
}