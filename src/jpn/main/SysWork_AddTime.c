#include "../game/system_calls.h"

void SysWork_AddTime(int ticks) {
    int time = SysWork_GetTime();
    int next = (ticks * 255) / 255 + time;

    if (next > 255) {
        next = 255;
    }
    SysWork_SetTime(next);
}
