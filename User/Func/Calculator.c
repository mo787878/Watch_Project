#include "Calculator.h"

#include <limits.h>
#include <stddef.h>

typedef struct
{
    const char *cursor;
    bool error;
} calculator_parser_t;

static bool Calculator_IsOperator(char value)
{
    return value == '+' ||
           value == '-' ||
           value == '*' ||
           value == '/';
}

static bool Calculator_SetError(
    calculator_t *calculator)
{
    calculator->error = true;
    calculator->just_evaluated = false;
    return false;
}

static bool Calculator_AppendCharacter(
    calculator_t *calculator,
    char value)
{
    if (calculator->expression_length + 1U >=
        CALCULATOR_EXPRESSION_SIZE)
    {
        return Calculator_SetError(calculator);
    }

    calculator->expression[calculator->expression_length] = value;

    calculator->expression_length++;

    calculator->expression[calculator->expression_length] = '\0';

    return true;
}

static void Calculator_FormatResult(
    calculator_t *calculator,
    int32_t result)
{
    char digits[11];
    uint8_t digit_count = 0U;
    uint8_t output_index = 0U;
    int64_t magnitude;

    magnitude = result < 0
                    ? -(int64_t)result
                    : (int64_t)result;

    do
    {
        digits[digit_count] =
            (char)('0' + (magnitude % 10));

        magnitude /= 10;
        digit_count++;
    } while (magnitude > 0);

    if (result < 0)
    {
        calculator->expression[output_index++] = '-';
    }

    while (digit_count > 0U)
    {
        digit_count--;

        calculator->expression[output_index++] =
            digits[digit_count];
    }

    calculator->expression[output_index] = '\0';
    calculator->expression_length = output_index;
}

static bool Calculator_ParseNumber(
    calculator_parser_t *parser,
    uint32_t *number)
{
    uint32_t value = 0U;
    uint8_t digit;
    bool has_digit = false;

    while (*parser->cursor >= '0' &&
           *parser->cursor <= '9')
    {
        digit = (uint8_t)(*parser->cursor - '0');

        if (value >
            ((uint32_t)INT32_MAX - digit) / 10U)
        {
            parser->error = true;
            return false;
        }

        value = value * 10U + digit;
        has_digit = true;
        parser->cursor++;
    }

    if (!has_digit)
    {
        parser->error = true;
        return false;
    }

    *number = value;
    return true;
}

static bool Calculator_ParseFactor(
    calculator_parser_t *parser,
    int32_t *value)
{
    uint32_t number;
    bool negative = false;

    if (*parser->cursor == '-')
    {
        negative = true;
        parser->cursor++;
    }

    if (!Calculator_ParseNumber(parser, &number))
    {
        return false;
    }

    if (negative)
    {
        *value = -(int32_t)number;
    }
    else
    {
        *value = (int32_t)number;
    }

    return true;
}

static bool Calculator_ApplyOperation(
    int64_t left,
    int64_t right,
    char operation,
    int32_t *result)
{
    int64_t value;

    switch (operation)
    {
    case '+':
        value = left + right;
        break;

    case '-':
        value = left - right;
        break;

    case '*':
        value = left * right;
        break;

    case '/':
        if (right == 0)
        {
            return false;
        }

        value = left / right;
        break;

    default:
        return false;
    }

    if (value > INT32_MAX ||
        value < INT32_MIN)
    {
        return false;
    }

    *result = (int32_t)value;
    return true;
}

static bool Calculator_ParseTerm(
    calculator_parser_t *parser,
    int32_t *result)
{
    int32_t left;
    int32_t right;
    int32_t calculated;
    char operation;

    if (!Calculator_ParseFactor(parser, &left))
    {
        return false;
    }

    while (*parser->cursor == '*' ||
           *parser->cursor == '/')
    {
        operation = *parser->cursor;
        parser->cursor++;

        if (!Calculator_ParseFactor(
                parser,
                &right))
        {
            return false;
        }

        if (!Calculator_ApplyOperation(
                left,
                right,
                operation,
                &calculated))
        {
            parser->error = true;
            return false;
        }

        left = calculated;
    }

    *result = left;
    return true;
}

static bool Calculator_ParseExpression(
    calculator_parser_t *parser,
    int32_t *result)
{
    int32_t left;
    int32_t right;
    int32_t calculated;
    char operation;

    if (!Calculator_ParseTerm(parser, &left))
    {
        return false;
    }

    while (*parser->cursor == '+' ||
           *parser->cursor == '-')
    {
        operation = *parser->cursor;
        parser->cursor++;

        if (!Calculator_ParseTerm(
                parser,
                &right))
        {
            return false;
        }

        if (!Calculator_ApplyOperation(
                left,
                right,
                operation,
                &calculated))
        {
            parser->error = true;
            return false;
        }

        left = calculated;
    }

    *result = left;
    return true;
}

static bool Calculator_EvaluateExpression(
    const char *expression,
    int32_t *result)
{
    calculator_parser_t parser;
    int32_t value;

    parser.cursor = expression;
    parser.error = false;

    if (!Calculator_ParseExpression(
            &parser,
            &value))
    {
        return false;
    }

    if (*parser.cursor != '\0' ||
        parser.error)
    {
        return false;
    }

    *result = value;
    return true;
}

void Calculator_Init(calculator_t *calculator)
{
    if (calculator == NULL)
    {
        return;
    }

    calculator->expression[0] = '\0';
    calculator->expression_length = 0U;
    calculator->value = 0;
    calculator->just_evaluated = false;
    calculator->error = false;
}

bool Calculator_InputDigit(
    calculator_t *calculator,
    uint8_t digit)
{
    bool starts_new_number;

    if (calculator == NULL ||
        calculator->error ||
        digit > 9U)
    {
        return false;
    }

    if (calculator->just_evaluated)
    {
        calculator->expression[0] = '\0';
        calculator->expression_length = 0U;
        calculator->value = 0;
        calculator->just_evaluated = false;
    }

    starts_new_number =
        calculator->expression_length == 0U ||
        Calculator_IsOperator(
            calculator->expression[calculator->expression_length - 1U]);

    if (!Calculator_AppendCharacter(
            calculator,
            (char)('0' + digit)))
    {
        return false;
    }

    if (starts_new_number)
    {
        calculator->value = (int32_t)digit;
        return true;
    }

    if (calculator->value >
        (INT32_MAX - (int32_t)digit) / 10)
    {
        return Calculator_SetError(calculator);
    }

    calculator->value =
        calculator->value * 10 +
        (int32_t)digit;

    return true;
}

bool Calculator_InputOperator(
    calculator_t *calculator,
    char operation)
{
    if (calculator == NULL ||
        calculator->error ||
        !Calculator_IsOperator(operation))
    {
        return false;
    }

    if (calculator->expression_length == 0U)
    {
        if (!Calculator_AppendCharacter(
                calculator,
                '0'))
        {
            return false;
        }
    }

    if (Calculator_IsOperator(
            calculator->expression[calculator->expression_length - 1U]))
    {
        calculator->expression[calculator->expression_length - 1U] =
            operation;
    }
    else
    {
        if (!Calculator_AppendCharacter(
                calculator,
                operation))
        {
            return false;
        }
    }

    calculator->just_evaluated = false;
    return true;
}

bool Calculator_InputEquals(
    calculator_t *calculator)
{
    int32_t result;

    if (calculator == NULL ||
        calculator->error)
    {
        return false;
    }

    while (calculator->expression_length > 0U &&
           Calculator_IsOperator(
               calculator->expression[calculator->expression_length - 1U]))
    {
        calculator->expression_length--;

        calculator->expression[calculator->expression_length] = '\0';
    }

    if (calculator->expression_length == 0U)
    {
        calculator->value = 0;
        calculator->just_evaluated = true;
        return true;
    }

    if (!Calculator_EvaluateExpression(
            calculator->expression,
            &result))
    {
        return Calculator_SetError(calculator);
    }

    calculator->value = result;
    Calculator_FormatResult(calculator, result);
    calculator->just_evaluated = true;

    return true;
}

void Calculator_Clear(
    calculator_t *calculator)
{
    Calculator_Init(calculator);
}

int32_t Calculator_GetDisplay(
    const calculator_t *calculator)
{
    if (calculator == NULL)
    {
        return 0;
    }

    return calculator->value;
}

const char *Calculator_GetExpression(
    const calculator_t *calculator)
{
    if (calculator == NULL)
    {
        return "";
    }

    return calculator->expression;
}

bool Calculator_HasError(
    const calculator_t *calculator)
{
    if (calculator == NULL)
    {
        return true;
    }

    return calculator->error;
}