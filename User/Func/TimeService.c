#include "TimeService.h"

#include "rtc.h"

#include <stddef.h>

static bool TimeService_IsLeapYear(uint16_t year)
{
    return ((year % 4U == 0U) &&
            (year % 100U != 0U)) ||
           (year % 400U == 0U);
}

static uint8_t TimeService_CalculateWeekday(
    uint16_t year,
    uint8_t month,
    uint8_t day)
{
    static const uint8_t offsets[12] = {
        0U, 3U, 2U, 5U, 0U, 3U,
        5U, 1U, 4U, 6U, 2U, 4U
    };

    uint32_t y = year;
    uint32_t value;
    uint8_t weekday;

    if (month < 3U)
    {
        y--;
    }

    value =
        y +
        y / 4U -
        y / 100U +
        y / 400U +
        offsets[month - 1U] +
        day;

    weekday = (uint8_t)(value % 7U);

    return weekday == 0U ? 7U : weekday;
}

void TimeService_Init(void)
{
    /*
     * RTC clock and first-boot date/time initialization
     * are handled by MX_RTC_Init().
     */
}

bool TimeService_Read(watch_time_t *time)
{
    RTC_TimeTypeDef rtc_time = {0};
    RTC_DateTypeDef rtc_date = {0};

    if (time == NULL)
    {
        return false;
    }

    if (HAL_RTC_GetTime(
            &hrtc,
            &rtc_time,
            RTC_FORMAT_BIN) != HAL_OK)
    {
        return false;
    }

    /*
     * STM32F4 requires reading the date after the time
     * to unlock the RTC shadow registers.
     */
    if (HAL_RTC_GetDate(
            &hrtc,
            &rtc_date,
            RTC_FORMAT_BIN) != HAL_OK)
    {
        return false;
    }

    time->year = 2000U + rtc_date.Year;
    time->month = rtc_date.Month;
    time->day = rtc_date.Date;
    time->weekday = rtc_date.WeekDay;
    time->hours = rtc_time.Hours;
    time->minutes = rtc_time.Minutes;
    time->seconds = rtc_time.Seconds;

    return true;
}

bool TimeService_SetTime(
    uint8_t hours,
    uint8_t minutes,
    uint8_t seconds)
{
    RTC_TimeTypeDef rtc_time = {0};

    if (hours > 23U ||
        minutes > 59U ||
        seconds > 59U)
    {
        return false;
    }

    rtc_time.Hours = hours;
    rtc_time.Minutes = minutes;
    rtc_time.Seconds = seconds;
    rtc_time.DayLightSaving =
        RTC_DAYLIGHTSAVING_NONE;
    rtc_time.StoreOperation =
        RTC_STOREOPERATION_RESET;

    return HAL_RTC_SetTime(
               &hrtc,
               &rtc_time,
               RTC_FORMAT_BIN) == HAL_OK;
}

bool TimeService_SetDate(
    uint16_t year,
    uint8_t month,
    uint8_t day)
{
    RTC_DateTypeDef rtc_date = {0};
    uint8_t max_day;

    if (year < 2000U ||
        year > 2099U ||
        month < 1U ||
        month > 12U)
    {
        return false;
    }

    max_day = TimeService_DaysInMonth(year, month);

    if (day < 1U || day > max_day)
    {
        return false;
    }

    rtc_date.Year = (uint8_t)(year - 2000U);
    rtc_date.Month = month;
    rtc_date.Date = day;
    rtc_date.WeekDay =
        TimeService_CalculateWeekday(
            year,
            month,
            day);

    return HAL_RTC_SetDate(
               &hrtc,
               &rtc_date,
               RTC_FORMAT_BIN) == HAL_OK;
}

uint8_t TimeService_DaysInMonth(
    uint16_t year,
    uint8_t month)
{
    static const uint8_t days[12] = {
        31U, 28U, 31U, 30U, 31U, 30U,
        31U, 31U, 30U, 31U, 30U, 31U
    };

    if (month < 1U || month > 12U)
    {
        return 0U;
    }

    if (month == 2U &&
        TimeService_IsLeapYear(year))
    {
        return 29U;
    }

    return days[month - 1U];
}