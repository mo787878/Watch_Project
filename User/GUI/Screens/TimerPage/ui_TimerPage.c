#include "ui_TimerPage.h"

#include "PageManager.h"

typedef enum
{
    TIMER_PAGE_STOPPED = 0,
    TIMER_PAGE_RUNNING,
    TIMER_PAGE_PAUSED,
    TIMER_PAGE_FINISHED
} timer_page_state_t;

lv_obj_t *ui_TimerPage = NULL;

static lv_obj_t *ui_TimerPageTimeLabel = NULL;
static lv_obj_t *ui_TimerPageSelectedLabel = NULL;
static lv_obj_t *ui_TimerPageStartLabel = NULL;

static lv_obj_t *ui_TimerPageMinusButton = NULL;
static lv_obj_t *ui_TimerPagePlusButton = NULL;

static lv_timer_t *ui_TimerPageTimer = NULL;

static timer_page_state_t timer_state =
    TIMER_PAGE_STOPPED;

static uint8_t selected_minutes = 5U;
static uint32_t remaining_ms = 0U;
static uint32_t last_tick = 0U;

static lv_obj_t *create_button(
    lv_obj_t *parent,
    const char *text,
    lv_coord_t x,
    lv_coord_t y,
    lv_coord_t width,
    lv_coord_t height,
    lv_event_cb_t callback,
    lv_obj_t **label_out)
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

    if (label_out != NULL)
    {
        *label_out = label;
    }

    lv_obj_add_event_cb(
        button,
        callback,
        LV_EVENT_CLICKED,
        NULL);

    return button;
}

static void update_time_label(void)
{
    uint32_t total_seconds;
    uint32_t minutes;
    uint32_t seconds;

    if (timer_state == TIMER_PAGE_FINISHED)
    {
        lv_label_set_text(
            ui_TimerPageTimeLabel,
            "TIME UP");
        return;
    }

    total_seconds = (remaining_ms + 999U) / 1000U;
    minutes = total_seconds / 60U;
    seconds = total_seconds % 60U;

    lv_label_set_text_fmt(
        ui_TimerPageTimeLabel,
        "%02u:%02u",
        (unsigned int)minutes,
        (unsigned int)seconds);
}

static void update_selected_label(void)
{
    lv_label_set_text_fmt(
        ui_TimerPageSelectedLabel,
        "SET: %u MIN",
        (unsigned int)selected_minutes);
}

static void update_controls(void)
{
    if (timer_state == TIMER_PAGE_RUNNING)
    {
        lv_label_set_text(
            ui_TimerPageStartLabel,
            "PAUSE");

        lv_obj_add_state(
            ui_TimerPageMinusButton,
            LV_STATE_DISABLED);
        lv_obj_add_state(
            ui_TimerPagePlusButton,
            LV_STATE_DISABLED);
    }
    else
    {
        lv_label_set_text(
            ui_TimerPageStartLabel,
            "START");

        lv_obj_clear_state(
            ui_TimerPageMinusButton,
            LV_STATE_DISABLED);
        lv_obj_clear_state(
            ui_TimerPagePlusButton,
            LV_STATE_DISABLED);
    }
}

static void update_elapsed_time(void)
{
    uint32_t now;
    uint32_t elapsed;

    if (timer_state != TIMER_PAGE_RUNNING)
    {
        return;
    }

    now = lv_tick_get();
    elapsed = now - last_tick;
    last_tick = now;

    if (elapsed >= remaining_ms)
    {
        remaining_ms = 0U;
        timer_state = TIMER_PAGE_FINISHED;
    }
    else
    {
        remaining_ms -= elapsed;
    }
}

static void minus_event_cb(lv_event_t *event)
{
    (void)event;

    if (timer_state == TIMER_PAGE_RUNNING)
    {
        return;
    }

    if (selected_minutes > 1U)
    {
        selected_minutes--;
    }

    remaining_ms =
        (uint32_t)selected_minutes * 60U * 1000U;
    timer_state = TIMER_PAGE_STOPPED;

    update_selected_label();
    update_time_label();
    update_controls();
}

static void plus_event_cb(lv_event_t *event)
{
    (void)event;

    if (timer_state == TIMER_PAGE_RUNNING)
    {
        return;
    }

    if (selected_minutes < 60U)
    {
        selected_minutes++;
    }

    remaining_ms =
        (uint32_t)selected_minutes * 60U * 1000U;
    timer_state = TIMER_PAGE_STOPPED;

    update_selected_label();
    update_time_label();
    update_controls();
}

static void start_pause_event_cb(lv_event_t *event)
{
    (void)event;

    if (timer_state == TIMER_PAGE_RUNNING)
    {
        update_elapsed_time();

        if (timer_state == TIMER_PAGE_RUNNING)
        {
            timer_state = TIMER_PAGE_PAUSED;
        }
    }
    else
    {
        if (timer_state == TIMER_PAGE_FINISHED)
        {
            remaining_ms =
                (uint32_t)selected_minutes *
                60U * 1000U;
        }

        last_tick = lv_tick_get();
        timer_state = TIMER_PAGE_RUNNING;
    }

    update_time_label();
    update_controls();
}

static void reset_event_cb(lv_event_t *event)
{
    (void)event;

    remaining_ms =
        (uint32_t)selected_minutes * 60U * 1000U;
    timer_state = TIMER_PAGE_STOPPED;

    update_time_label();
    update_controls();
}

static void back_event_cb(lv_event_t *event)
{
    (void)event;
    Page_Back();
}

static void timer_callback(lv_timer_t *timer)
{
    (void)timer;

    if (timer_state != TIMER_PAGE_RUNNING)
    {
        return;
    }

    update_elapsed_time();
    update_time_label();
    update_controls();
}

void ui_TimerPage_init(void)
{
    lv_obj_t *title;

    selected_minutes = 5U;
    remaining_ms =
        (uint32_t)selected_minutes * 60U * 1000U;
    timer_state = TIMER_PAGE_STOPPED;
    last_tick = 0U;

    ui_TimerPage = lv_obj_create(NULL);

    lv_obj_set_style_bg_color(
        ui_TimerPage,
        lv_color_black(),
        0);
    lv_obj_set_style_text_color(
        ui_TimerPage,
        lv_color_white(),
        0);
    lv_obj_clear_flag(
        ui_TimerPage,
        LV_OBJ_FLAG_SCROLLABLE);

    title = lv_label_create(ui_TimerPage);
    lv_label_set_text(title, "TIMER");
    lv_obj_align(
        title,
        LV_ALIGN_TOP_MID,
        0,
        15);

    ui_TimerPageSelectedLabel =
        lv_label_create(ui_TimerPage);
    lv_obj_align(
        ui_TimerPageSelectedLabel,
        LV_ALIGN_TOP_MID,
        0,
        48);

    ui_TimerPageTimeLabel =
        lv_label_create(ui_TimerPage);
    lv_obj_align(
        ui_TimerPageTimeLabel,
        LV_ALIGN_TOP_MID,
        0,
        78);

    ui_TimerPageMinusButton = create_button(
        ui_TimerPage,
        "-",
        -50,
        -5,
        55,
        40,
        minus_event_cb,
        NULL);

    ui_TimerPagePlusButton = create_button(
        ui_TimerPage,
        "+",
        50,
        -5,
        55,
        40,
        plus_event_cb,
        NULL);

    create_button(
        ui_TimerPage,
        "START",
        -50,
        45,
        90,
        40,
        start_pause_event_cb,
        &ui_TimerPageStartLabel);

    create_button(
        ui_TimerPage,
        "RESET",
        50,
        45,
        90,
        40,
        reset_event_cb,
        NULL);

    create_button(
        ui_TimerPage,
        "BACK",
        0,
        95,
        110,
        36,
        back_event_cb,
        NULL);

    ui_TimerPageTimer = lv_timer_create(
        timer_callback,
        100,
        NULL);

    update_selected_label();
    update_time_label();
    update_controls();

    lv_disp_load_scr(ui_TimerPage);
}

void ui_TimerPage_deinit(void)
{
    if (ui_TimerPageTimer != NULL)
    {
        lv_timer_del(ui_TimerPageTimer);
        ui_TimerPageTimer = NULL;
    }

    if (ui_TimerPage != NULL)
    {
        lv_obj_del(ui_TimerPage);
    }

    ui_TimerPage = NULL;
    ui_TimerPageTimeLabel = NULL;
    ui_TimerPageSelectedLabel = NULL;
    ui_TimerPageStartLabel = NULL;
    ui_TimerPageMinusButton = NULL;
    ui_TimerPagePlusButton = NULL;

    timer_state = TIMER_PAGE_STOPPED;
    remaining_ms = 0U;
    last_tick = 0U;
}