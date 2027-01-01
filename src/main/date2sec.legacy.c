#include "game/clock_read.h"
#include "game/rtc_date.h"

extern int RTC_GetDate(void *date);
extern int RTC_GetTime(void *time);
extern long long RTC_ConvertDateTimeToSecond(void *date, void *time);

#define SECONDS_1970_TO_2000 946684800

/* Seconds since 1970; the clock counts from 2000. */
int date2sec(void) {
    RtcDate date;
    RtcTime time;

    RTC_GetDate(&date);
    RTC_GetTime(&time);
    return (int)RTC_ConvertDateTimeToSecond(&date, &time) + SECONDS_1970_TO_2000;
}
