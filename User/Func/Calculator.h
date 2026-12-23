#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <stdbool.h>
#include <stdint.h>

#define CALCULATOR_EXPRESSION_SIZE 40U

typedef struct
{
    char expression[CALCULATOR_EXPRESSION_SIZE];
    uint8_t expression_length;
    int32_t value;
    bool just_evaluated;
    bool error;
} calculator_t;

void Calculator_Init(calculator_t *calculator);

bool Calculator_InputDigit(
    calculator_t *calculator,
    uint8_t digit);

bool Calculator_InputOperator(
    calculator_t *calculator,
    char operation);

bool Calculator_InputEquals(
    calculator_t *calculator);

void Calculator_Clear(calculator_t *calculator);

int32_t Calculator_GetDisplay(
    const calculator_t *calculator);

const char *Calculator_GetExpression(
    const calculator_t *calculator);

bool Calculator_HasError(
    const calculator_t *calculator);

#endif