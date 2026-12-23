#include "ui_Game2048Page.h"

#include "Game2048.h"
#include "PageManager.h"

#define TILE_GAP_X 52
#define TILE_GAP_Y 38
#define TILE_WIDTH 48
#define TILE_HEIGHT 34

lv_obj_t *ui_Game2048Page = NULL;

static lv_obj_t *ui_Game2048PageBoard = NULL;
static lv_obj_t *ui_Game2048PageScoreLabel = NULL;
static lv_obj_t *ui_Game2048PageStatusLabel = NULL;

static lv_obj_t *ui_Game2048PageCells
    [GAME2048_SIZE][GAME2048_SIZE];

static lv_obj_t *ui_Game2048PageCellLabels
    [GAME2048_SIZE][GAME2048_SIZE];

static game2048_t game;

static game2048_move_t direction_actions[4] = {
    GAME2048_LEFT,
    GAME2048_UP,
    GAME2048_DOWN,
    GAME2048_RIGHT};

static lv_color_t get_tile_color(uint16_t value)
{
    switch (value)
    {
    case 0U:
        return lv_color_hex(0x202020);

    case 2U:
        return lv_color_hex(0xEEE4DA);

    case 4U:
        return lv_color_hex(0xEDE0C8);

    case 8U:
        return lv_color_hex(0xF2B179);

    case 16U:
        return lv_color_hex(0xF59563);

    case 32U:
        return lv_color_hex(0xF67C5F);

    case 64U:
        return lv_color_hex(0xF65E3B);

    case 128U:
        return lv_color_hex(0xEDCF72);

    case 256U:
        return lv_color_hex(0xEDCC61);

    case 512U:
        return lv_color_hex(0xEDC850);

    case 1024U:
        return lv_color_hex(0xEDC53F);

    case 2048U:
        return lv_color_hex(0xEDC22E);

    default:
        return lv_color_hex(0x3C3A32);
    }
}

static lv_color_t get_tile_text_color(uint16_t value)
{
    if (value == 2U || value == 4U)
    {
        return lv_color_black();
    }

    return lv_color_white();
}

static lv_obj_t *create_text_button(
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
    lv_obj_t *label = lv_label_create(button);

    lv_obj_set_size(button, width, height);
    lv_obj_align(button, align, x, y);

    lv_label_set_text(label, text);
    lv_obj_center(label);

    lv_obj_add_event_cb(
        button,
        callback,
        LV_EVENT_CLICKED,
        user_data);

    return button;
}

static void update_board(void)
{
    uint8_t row;
    uint8_t column;
    uint16_t value;

    for (row = 0U; row < GAME2048_SIZE; row++)
    {
        for (column = 0U;
             column < GAME2048_SIZE;
             column++)
        {
            value = Game2048_GetCell(
                &game,
                row,
                column);

            lv_obj_set_style_bg_color(
                ui_Game2048PageCells[row][column],
                get_tile_color(value),
                0);

            lv_obj_set_style_text_color(
                ui_Game2048PageCellLabels[row][column],
                get_tile_text_color(value),
                0);

            if (value == 0U)
            {
                lv_label_set_text(
                    ui_Game2048PageCellLabels[row][column],
                    "");
            }
            else
            {
                lv_label_set_text_fmt(
                    ui_Game2048PageCellLabels[row][column],
                    "%u",
                    (unsigned int)value);
            }
        }
    }

    lv_label_set_text_fmt(
        ui_Game2048PageScoreLabel,
        "SCORE: %u",
        (unsigned int)Game2048_GetScore(&game));

    if (Game2048_IsGameOver(&game))
    {
        lv_label_set_text(
            ui_Game2048PageStatusLabel,
            "GAME OVER");

        lv_obj_clear_flag(
            ui_Game2048PageStatusLabel,
            LV_OBJ_FLAG_HIDDEN);
    }
    else if (Game2048_IsWon(&game))
    {
        lv_label_set_text(
            ui_Game2048PageStatusLabel,
            "YOU WIN");

        lv_obj_clear_flag(
            ui_Game2048PageStatusLabel,
            LV_OBJ_FLAG_HIDDEN);
    }
    else
    {
        lv_obj_add_flag(
            ui_Game2048PageStatusLabel,
            LV_OBJ_FLAG_HIDDEN);
    }
}

static void direction_button_event_cb(lv_event_t *event)
{
    game2048_move_t *move =
        lv_event_get_user_data(event);

    if (move == NULL)
    {
        return;
    }

    if (Game2048_Move(&game, *move))
    {
        update_board();
    }
}

static void new_button_event_cb(lv_event_t *event)
{
    (void)event;

    Game2048_Restart(
        &game,
        lv_tick_get() ^ 0x2048U);

    update_board();
}

static void back_button_event_cb(lv_event_t *event)
{
    if (lv_event_get_code(event) == LV_EVENT_CLICKED)
    {
        Page_Back();
    }
}

void ui_Game2048Page_init(void)
{
    lv_obj_t *title;
    uint8_t row;
    uint8_t column;

    Game2048_Init(
        &game,
        lv_tick_get() ^ 0x2048U);

    ui_Game2048Page = lv_obj_create(NULL);

    lv_obj_set_style_bg_color(
        ui_Game2048Page,
        lv_color_black(),
        0);
    lv_obj_set_style_text_color(
        ui_Game2048Page,
        lv_color_white(),
        0);
    lv_obj_clear_flag(
        ui_Game2048Page,
        LV_OBJ_FLAG_SCROLLABLE);

    title = lv_label_create(ui_Game2048Page);
    lv_label_set_text(title, "2048");
    lv_obj_align(
        title,
        LV_ALIGN_TOP_MID,
        0,
        10);

    create_text_button(
        ui_Game2048Page,
        "NEW",
        5,
        5,
        52,
        28,
        LV_ALIGN_TOP_LEFT,
        new_button_event_cb,
        NULL);

    create_text_button(
        ui_Game2048Page,
        "BACK",
        -5,
        5,
        52,
        28,
        LV_ALIGN_TOP_RIGHT,
        back_button_event_cb,
        NULL);

    ui_Game2048PageScoreLabel =
        lv_label_create(ui_Game2048Page);
    lv_label_set_text(
        ui_Game2048PageScoreLabel,
        "SCORE: 0");
    lv_obj_align(
        ui_Game2048PageScoreLabel,
        LV_ALIGN_TOP_MID,
        0,
        38);

    ui_Game2048PageBoard =
        lv_obj_create(ui_Game2048Page);

    lv_obj_set_size(
        ui_Game2048PageBoard,
        204,
        148);
    lv_obj_align(
        ui_Game2048PageBoard,
        LV_ALIGN_TOP_MID,
        0,
        64);
    lv_obj_set_style_bg_color(
        ui_Game2048PageBoard,
        lv_color_hex(0x303030),
        0);
    lv_obj_set_style_border_width(
        ui_Game2048PageBoard,
        0,
        0);
    lv_obj_set_style_pad_all(
        ui_Game2048PageBoard,
        0,
        0);
    lv_obj_clear_flag(
        ui_Game2048PageBoard,
        LV_OBJ_FLAG_SCROLLABLE);

    for (row = 0U; row < GAME2048_SIZE; row++)
    {
        for (column = 0U;
             column < GAME2048_SIZE;
             column++)
        {
            lv_obj_t *cell =
                lv_obj_create(ui_Game2048PageBoard);

            lv_obj_t *label =
                lv_label_create(cell);

            lv_obj_set_size(
                cell,
                TILE_WIDTH,
                TILE_HEIGHT);
            lv_obj_set_pos(
                cell,
                column * TILE_GAP_X,
                row * TILE_GAP_Y);

            lv_obj_set_style_border_width(
                cell,
                0,
                0);
            lv_obj_set_style_radius(
                cell,
                4,
                0);
            lv_obj_set_style_pad_all(
                cell,
                0,
                0);
            lv_obj_clear_flag(
                cell,
                LV_OBJ_FLAG_SCROLLABLE);

            lv_obj_center(label);

            ui_Game2048PageCells[row][column] =
                cell;

            ui_Game2048PageCellLabels[row][column] =
                label;
        }
    }

    ui_Game2048PageStatusLabel =
        lv_obj_create(ui_Game2048PageBoard);

    lv_obj_set_size(
        ui_Game2048PageStatusLabel,
        150,
        42);
    lv_obj_center(
        ui_Game2048PageStatusLabel);
    lv_obj_set_style_bg_color(
        ui_Game2048PageStatusLabel,
        lv_color_hex(0x101010),
        0);
    lv_obj_set_style_bg_opa(
        ui_Game2048PageStatusLabel,
        LV_OPA_COVER,
        0);
    lv_obj_set_style_border_width(
        ui_Game2048PageStatusLabel,
        1,
        0);
    lv_obj_set_style_border_color(
        ui_Game2048PageStatusLabel,
        lv_color_white(),
        0);

    {
        lv_obj_t *status_text =
            lv_label_create(
                ui_Game2048PageStatusLabel);

        lv_label_set_text(
            status_text,
            "GAME OVER");
        lv_obj_center(status_text);
    }

    lv_obj_add_flag(
        ui_Game2048PageStatusLabel,
        LV_OBJ_FLAG_HIDDEN);

    create_text_button(
        ui_Game2048Page,
        "L",
        -78,
        -6,
        50,
        34,
        LV_ALIGN_BOTTOM_MID,
        direction_button_event_cb,
        &direction_actions[0]);

    create_text_button(
        ui_Game2048Page,
        "U",
        -26,
        -6,
        50,
        34,
        LV_ALIGN_BOTTOM_MID,
        direction_button_event_cb,
        &direction_actions[1]);

    create_text_button(
        ui_Game2048Page,
        "D",
        26,
        -6,
        50,
        34,
        LV_ALIGN_BOTTOM_MID,
        direction_button_event_cb,
        &direction_actions[2]);

    create_text_button(
        ui_Game2048Page,
        "R",
        78,
        -6,
        50,
        34,
        LV_ALIGN_BOTTOM_MID,
        direction_button_event_cb,
        &direction_actions[3]);

    update_board();

    lv_disp_load_scr(ui_Game2048Page);
}

void ui_Game2048Page_deinit(void)
{
    uint8_t row;
    uint8_t column;

    if (ui_Game2048Page != NULL)
    {
        lv_obj_del(ui_Game2048Page);
    }

    ui_Game2048Page = NULL;
    ui_Game2048PageBoard = NULL;
    ui_Game2048PageScoreLabel = NULL;
    ui_Game2048PageStatusLabel = NULL;

    for (row = 0U; row < GAME2048_SIZE; row++)
    {
        for (column = 0U;
             column < GAME2048_SIZE;
             column++)
        {
            ui_Game2048PageCells[row][column] = NULL;
            ui_Game2048PageCellLabels[row][column] =
                NULL;
        }
    }
}