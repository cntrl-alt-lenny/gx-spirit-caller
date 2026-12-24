/* date2sec: now = RTC_ConvertDateTimeToSecond(date, time) + 0x386d4380 (a fixed epoch offset). */
extern int RTC_GetDate(void *a);
extern int RTC_GetTime(void *b);
extern long long RTC_ConvertDateTimeToSecond(void *a, void *b);

int date2sec(void) {
    char date[16];
    char time[12];
    RTC_GetDate(date);
    RTC_GetTime(time);
    return (int)RTC_ConvertDateTimeToSecond(date, time) + 0x386d4380;
}
