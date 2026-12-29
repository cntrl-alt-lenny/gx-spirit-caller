#include "../game/rtc_data.h"
#include "game/rtc_date.h"

unsigned int RTC_ConvertDateToDay(RtcDate *d) {
    unsigned int days;

    if ((unsigned int)d->year >= 100 || (unsigned int)d->month < 1 || (unsigned int)d->month > 12 || (unsigned int)d->day < 1 || (unsigned int)d->day > 31 ||
        d->weekday >= 7 || (unsigned int)d->month < 1 || (unsigned int)d->month > 12) {
        return -1;
    }
    days = (unsigned int)d->day - 1 + gRtcDaysBeforeMonth[(unsigned int)d->month];
    if ((unsigned int)d->month >= 3 && ((unsigned int)d->year & 3) == 0) {
        days++;
    }
    return (unsigned int)d->year * 365 + days + (((unsigned int)d->year + 3) >> 2);
}
