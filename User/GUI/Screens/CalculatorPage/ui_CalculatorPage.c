#include "ui_CalculatorPage.h"

#include "Calculator.h"
#include "PageManager.h"

    lv_obj_t *ui_CalculatorPage = NULL;

static lv_obj_t *ui_CalculatorPageDisplayLabel = NULL;
static lv_obj_t *ui_CalculatorPageKeypad = NULL;

static calculator_t calculator;

static const char *calculator_keypad_map[] = {
    "7", "8", "9", "/", "\n",
    "4", "5", "6", "*", "\n",
    "1", "2", "3", "-", "\n",
    "C", "0", "=", "+", ""};

static void update_display(void)
{
    const char *expression;

    if (Calculator_HasError(&calculator))
    {
        lv_label_set_text(
            ui_CalculatorPageDisplayLabel,
            "ERROR");
        return;
    }

    expression =
        Calculator_GetExpression(&calculator);

    if (expression[0] == '\0')
    {
        lv_label_set_text(
            ui_CalculatorPageDisplayLabel,
            "0");
    }
    else
    {
        lv_label_set_text(
            ui_CalculatorPageDisplayLabel,
            expression);
    }
}

static void keypad_event_cb(lv_event_t *event)
{
    lv_obj_t *keypad =
        lv_event_get_target(event);
    uint16_t button_id;

    if (lv_event_get_code(event) !=
        LV_EVENT_VALUE_CHANGED)
    {
        return;
    }

    button_id =
        lv_btnmatrix_get_selected_btn(keypad);

    if (button_id == LV_BTNMATRIX_BTN_NONE)
    {
        return;
    }

    switch (button_id)
    {
    case 0:
        Calculator_InputDigit(&calculator, 7U);
        break;

    case 1:
        Calculator_InputDigit(&calculator, 8U);
        break;

    case 2:
        Calculator_InputDigit(&calculator, 9U);
        break;

    case 3:
        Calculator_InputOperator(&calculator, '/');
        break;

    case 4:
        Calculator_InputDigit(&calculator, 4U);
        break;

    case 5:
        Calculator_InputDigit(&calculator, 5U);
        break;

    case 6:
        Calculator_InputDigit(&calculator, 6U);
        break;

    case 7:
        Calculator_InputOperator(&calculator, '*');
        break;

    case 8:
        Calculator_InputDigit(&calculator, 1U);
        break;

    case 9:
        Calculator_InputDigit(&calculator, 2U);
        break;

    case 10:
        Calculator_InputDigit(&calculator, 3U);
        break;

    case 11:
        Calculator_InputOperator(&calculator, '-');
        break;

    case 12:
        Calculator_Clear(&calculator);
        break;

    case 13:
        Calculator_InputDigit(&calculator, 0U);
        break;

    case 14:
        Calculator_InputEquals(&calculator);
        break;

    case 15:
        Calculator_InputOperator(&calculator, '+');
        break;

    default:
        break;
    }

    update_display();
}

static void back_button_event_cb(lv_event_t *event)
{
    if (lv_event_get_code(event) == LV_EVENT_CLICKED)
    {
        Page_Back();
    }
}

void ui_CalculatorPage_init(void)
{
    lv_obj_t *title;
    lv_obj_t *back_button;
    lv_obj_t *back_label;

    Calculator_Init(&calculator);

    ui_CalculatorPage = lv_obj_create(NULL);

    lv_obj_set_style_bg_color(
        ui_CalculatorPage,
        lv_color_black(),
        0);
    lv_obj_set_style_text_color(
        ui_CalculatorPage,
        lv_color_white(),
        0);
    lv_obj_clear_flag(
        ui_CalculatorPage,
        LV_OBJ_FLAG_SCROLLABLE);

    title = lv_label_create(ui_CalculatorPage);
    lv_label_set_text(title, "CALCULATOR");
    lv_obj_align(
        title,
        LV_ALIGN_TOP_MID,
        0,
        10);

    ui_CalculatorPageDisplayLabel =
        lv_label_create(ui_CalculatorPage);
    lv_label_set_text(
        ui_CalculatorPageDisplayLabel,
        "0");
    lv_obj_align(
        ui_CalculatorPageDisplayLabel,
        LV_ALIGN_TOP_MID,
        0,
        38);

    ui_CalculatorPageKeypad =
        lv_btnmatrix_create(ui_CalculatorPage);

    lv_btnmatrix_set_map(
        ui_CalculatorPageKeypad,
        calculator_keypad_map);

    lv_obj_set_size(
        ui_CalculatorPageKeypad,
        215,
        150);
    lv_obj_align(
        ui_CalculatorPageKeypad,
        LV_ALIGN_TOP_MID,
        0,
        72);

    lv_obj_set_style_bg_opa(
        ui_CalculatorPageKeypad,
        LV_OPA_TRANSP,
        LV_PART_MAIN);

    lv_obj_set_style_border_width(
        ui_CalculatorPageKeypad,
        0,
        LV_PART_MAIN);

    lv_obj_set_style_text_color(
        ui_CalculatorPageKeypad,
        lv_color_white(),
        LV_PART_ITEMS);

    lv_obj_set_style_bg_color(
        ui_CalculatorPageKeypad,
        lv_color_hex(0x303030),
        LV_PART_ITEMS);

    lv_obj_set_style_bg_opa(
        ui_CalculatorPageKeypad,
        LV_OPA_COVER,
        LV_PART_ITEMS);

    lv_obj_set_style_border_color(
        ui_CalculatorPageKeypad,
        lv_color_hex(0x707070),
        LV_PART_ITEMS);

    lv_obj_set_style_border_width(
        ui_CalculatorPageKeypad,
        1,
        LV_PART_ITEMS);

    lv_obj_set_style_radius(
        ui_CalculatorPageKeypad,
        4,
        LV_PART_ITEMS);

    lv_obj_add_event_cb(
        ui_CalculatorPageKeypad,
        keypad_event_cb,
        LV_EVENT_VALUE_CHANGED,
        NULL);

    back_button = lv_btn_create(ui_CalculatorPage);
    lv_obj_set_size(back_button, 110, 34);
    lv_obj_align(
        back_button,
        LV_ALIGN_BOTTOM_MID,
        0,
        -8);

    back_label = lv_label_create(back_button);
    lv_label_set_text(back_label, "BACK");
    lv_obj_center(back_label);

    lv_obj_add_event_cb(
        back_button,
        back_button_event_cb,
        LV_EVENT_CLICKED,
        NULL);

    lv_disp_load_scr(ui_CalculatorPage);
}

void ui_CalculatorPage_deinit(void)
{
    if (ui_CalculatorPage != NULL)
    {
        lv_obj_del(ui_CalculatorPage);
    }

    ui_CalculatorPage = NULL;
    ui_CalculatorPageDisplayLabel = NULL;
    ui_CalculatorPageKeypad = NULL;
}