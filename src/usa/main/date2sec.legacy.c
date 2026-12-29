/* date2sec: now = RTC_ConvertDateTimeToSecond(date, time) + 0x386d4380 (a fixed epoch offset). */
#include "../game/clock_read.h"

extern int RTC_GetDate(void *date);
extern int RTC_GetTime(void *time);
extern long long RTC_ConvertDateTimeToSecond(void *date, void *time);

int date2sec(void) {
    char date[16];
    char time[12];
    RTC_GetDate(date);
    RTC_GetTime(time);
    return (int)RTC_ConvertDateTimeToSecond(date, time) + 0x386d4380;
}
