#include <nitro/types.h>
#include <nitro/rtc.h>
#include <runtime/stdio.h>
#include <runtime/string.h>
#include <runtime/string_compare.h>

extern int func_020aaddc(const char *s);
extern char data_020fec28[];
extern const u8 *data_020febf8[];
extern int data_021aa460;
extern long long data_0219da68;
extern int data_0219da64;
int DwcAuth_SetServerTimeOffset(const char *s) {
    int date[4];
    int time[3];
    char buf[36];
    long long now, then;
    int i;
    if (!(func_020aaddc(s) != func_020aaddc(data_020fec28))) {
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
    data_021aa460 = 0;
    date[0] = atol(buf + 12);
    if (!(data_021aa460 == 34)) {
    date[0] -= 2000;
    date[1] = 13;
    for (i = 0; i < 12; i++) {
        if (strcmp(data_020febf8[i], (const u8 *)(buf + 8)) == 0) {
            date[1] = i + 1;
            break;
        }
    }
    if (!((unsigned int)date[1] > 12)) {
    data_021aa460 = 0;
    date[2] = atol(buf + 5);
    if (!(data_021aa460 == 34)) {
    data_021aa460 = 0;
    time[0] = atol(buf + 17);
    if (!(data_021aa460 == 34)) {
    data_021aa460 = 0;
    time[1] = atol(buf + 20);
    if (!(data_021aa460 == 34)) {
    data_021aa460 = 0;
    time[2] = atol(buf + 23);
    if (!(data_021aa460 == 34)) {
    then = RTC_ConvertDateTimeToSecond(date, time);
    if (!(then == -1)) {
    data_0219da68 = now - then;
    data_0219da64 = 1;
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


