#include "../game/system_calls.h"

void SysWork_AddDays(u32 days) {
    SavedSystem *system = SAVED_SYSTEM();
    u32 sum = days + system->day;

    if (sum > 0xffff) {
        system->day = 0xffff;
    } else {
        system->day = sum;
    }
}
