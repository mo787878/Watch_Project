#include "ui_AboutPage.h"

#include "PageManager.h"
#include "main.h"

lv_obj_t *ui_AboutPage = NULL;

static void back_button_event_cb(lv_event_t *event)
{
    if (lv_event_get_code(event) == LV_EVENT_CLICKED)
    {
        Page_Back();
    }
}

void ui_AboutPage_init(void)
{
    lv_mem_monitor_t monitor;
    uint32_t cpu_mhz;
    uint32_t free_kb;
    lv_obj_t *title;
    lv_obj_t *info_label;
    lv_obj_t *memory_label;
    lv_obj_t *back_button;
    lv_obj_t *back_label;

    cpu_mhz = (uint32_t)(SystemCoreClock / 1000000U);

    lv_mem_monitor(&monitor);

    free_kb = monitor.free_size / 1024U;

    ui_AboutPage = lv_obj_create(NULL);

    lv_obj_set_style_bg_color(
        ui_AboutPage,
        lv_color_black(),
        0);
    lv_obj_set_style_text_color(
        ui_AboutPage,
        lv_color_white(),
        0);
    lv_obj_clear_flag(
        ui_AboutPage,
        LV_OBJ_FLAG_SCROLLABLE);

    title = lv_label_create(ui_AboutPage);
    lv_label_set_text(title, "ABOUT");
    lv_obj_align(
        title,
        LV_ALIGN_TOP_MID,
        0,
        15);

    info_label = lv_label_create(ui_AboutPage);
    lv_obj_set_width(info_label, 210);
    lv_obj_set_style_text_align(
        info_label,
        LV_TEXT_ALIGN_CENTER,
        0);
    lv_label_set_text_fmt(
        info_label,
        "WATCH PROJECT\n"
        "MCU: STM32F411RETx\n"
        "CPU: %u MHz\n"
        "OS: FreeRTOS\n"
        "LVGL: %u.%u.%u",
        (unsigned int)cpu_mhz,
        (unsigned int)LVGL_VERSION_MAJOR,
        (unsigned int)LVGL_VERSION_MINOR,
        (unsigned int)LVGL_VERSION_PATCH);
    lv_obj_align(
        info_label,
        LV_ALIGN_TOP_MID,
        0,
        55);

    memory_label = lv_label_create(ui_AboutPage);
    lv_obj_set_width(memory_label, 210);
    lv_obj_set_style_text_align(
        memory_label,
        LV_TEXT_ALIGN_CENTER,
        0);
    lv_label_set_text_fmt(
        memory_label,
        "LVGL MEMORY\n"
        "Used: %u%%\n"
        "Free: %u KB\n"
        "Fragment: %u%%",
        (unsigned int)monitor.used_pct,
        (unsigned int)free_kb,
        (unsigned int)monitor.frag_pct);
    lv_obj_align(
        memory_label,
        LV_ALIGN_TOP_MID,
        0,
        150);

    back_button = lv_btn_create(ui_AboutPage);
    lv_obj_set_size(back_button, 130, 42);
    lv_obj_align(
        back_button,
        LV_ALIGN_BOTTOM_MID,
        0,
        -15);

    back_label = lv_label_create(back_button);
    lv_label_set_text(back_label, "BACK");
    lv_obj_center(back_label);

    lv_obj_add_event_cb(
        back_button,
        back_button_event_cb,
        LV_EVENT_CLICKED,
        NULL);

    lv_disp_load_scr(ui_AboutPage);
}

void ui_AboutPage_deinit(void)
{
    if (ui_AboutPage != NULL)
    {
        lv_obj_del(ui_AboutPage);
    }

    ui_AboutPage = NULL;
}