#include <nitro/rtc.h>

extern int data_021026dc;

unsigned short WM_GetNextTgid(void) {
    int time[3];
    unsigned int value;
    if (data_021026dc == 0x10000) {
        RTC_Init();
        if (RTC_GetTime(time) == 0) {
            data_021026dc = (unsigned short)(time[2] + (time[1] << 8));
        }
    }
    value = (unsigned short)(data_021026dc + 1);
    data_021026dc = value;
    return value;
}
