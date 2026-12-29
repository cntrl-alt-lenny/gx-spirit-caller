#include "../game/wireless_data.h"
#include "../game/wireless_library.h"
#include <nitro/rtc.h>

unsigned short WM_GetNextTgid(void) {
    int time[3];
    unsigned int value;
    if (gWmTgid == 0x10000) {
        RTC_Init();
        if (RTC_GetTime(time) == 0) {
            gWmTgid = (unsigned short)(time[2] + (time[1] << 8));
        }
    }
    value = (unsigned short)(gWmTgid + 1);
    gWmTgid = value;
    return value;
}
