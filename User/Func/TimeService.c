#include "TimeService.h"

#include "rtc.h"

void TimeService_Init(void)
{
    /*
     * RTC 时钟和首次日期时间初始化已经在
     * MX_RTC_Init() 中完成，这里暂时不需要额外操作。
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
     * STM32F4 必须先读取时间，再读取日期，
     * 以释放 RTC 影子寄存器。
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