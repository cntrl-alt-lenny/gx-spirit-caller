#include <nitro/rtc.h>

extern int data_021025fc;

unsigned short WM_GetNextTgid(void) {
    int time[3];
    unsigned int value;
    if (data_021025fc == 0x10000) {
        RTC_Init();
        if (RTC_GetTime(time) == 0) {
            data_021025fc = (unsigned short)(time[2] + (time[1] << 8));
        }
    }
    value = (unsigned short)(data_021025fc + 1);
    data_021025fc = value;
    return value;
}
