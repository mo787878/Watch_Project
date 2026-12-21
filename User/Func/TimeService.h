#ifndef TIME_SERVICE_H
#define TIME_SERVICE_H

#include <stdbool.h>
#include <stdint.h>

typedef struct
{
    uint16_t year;
    uint8_t month;
    uint8_t day;
    uint8_t weekday;
    uint8_t hours;
    uint8_t minutes;
    uint8_t seconds;
} watch_time_t;

void TimeService_Init(void);

bool TimeService_Read(watch_time_t *time);

bool TimeService_SetTime(
    uint8_t hours,
    uint8_t minutes,
    uint8_t seconds);

bool TimeService_SetDate(
    uint16_t year,
    uint8_t month,
    uint8_t day);

uint8_t TimeService_DaysInMonth(
    uint16_t year,
    uint8_t month);

#endif