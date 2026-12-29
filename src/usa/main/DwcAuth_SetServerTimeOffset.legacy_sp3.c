#include "../game/buddy_service.h"
#include "../game/dwc_http.h"
#include "../game/auth_months.h"

#include <nitro/types.h>
#include <nitro/rtc.h>
#include <runtime/stdio.h>
#include <runtime/string.h>
#include <runtime/string_compare.h>

extern char gDwcAuthSampleHttpDate[];
extern int gErrno;
extern long long gDwcAuthServerTimeOffset;
extern int gDwcAuthHasServerTimeOffset;
int DwcAuth_SetServerTimeOffset(const char *s) {
    int date[4];
    int time[3];
    char buf[36];
    long long now, then;
    int i;
    if (!(Runtime_GetStringLength(s) != Runtime_GetStringLength(gDwcAuthSampleHttpDate))) {
    if (!(s[7] != ' ')) {
    if (!(s[11] != ' ')) {
    if (!(s[16] != ' ')) {
    if (!(s[19] != ':')) {
    if (!(s[22] != ':')) {
    if (!(s[25] != ' ')) {
    if (!(RTC_GetDate(date) != 0)) {
    if (!(RTC_GetTime(time) != 0)) {
    now = RTC_ConvertDateTimeToSecond(date, time);
    if (!(now == -1)) {
    strcpy(buf, s);
    buf[7] = 0;
    buf[11] = 0;
    buf[16] = 0;
    buf[19] = 0;
    buf[22] = 0;
    buf[25] = 0;
    gErrno = 0;
    date[0] = atol(buf + 12);
    if (!(gErrno == 34)) {
    date[0] -= 2000;
    date[1] = 13;
    for (i = 0; i < 12; i++) {
        if (strcmp(gDwcAuthMonthNames[i], (const u8 *)(buf + 8)) == 0) {
            date[1] = i + 1;
            break;
        }
    }
    if (!((unsigned int)date[1] > 12)) {
    gErrno = 0;
    date[2] = atol(buf + 5);
    if (!(gErrno == 34)) {
    gErrno = 0;
    time[0] = atol(buf + 17);
    if (!(gErrno == 34)) {
    gErrno = 0;
    time[1] = atol(buf + 20);
    if (!(gErrno == 34)) {
    gErrno = 0;
    time[2] = atol(buf + 23);
    if (!(gErrno == 34)) {
    then = RTC_ConvertDateTimeToSecond(date, time);
    if (!(then == -1)) {
    gDwcAuthServerTimeOffset = now - then;
    gDwcAuthHasServerTimeOffset = 1;
    return 1;
    }
    }
    }
    }
    }
    }
    }
    }
    }
    }
    }
    }
    }
    }
    }
    }
    }
    return 0;
}


