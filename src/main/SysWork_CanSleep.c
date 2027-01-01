#include "game/system_calls.h"
#include "game/system_work.h"

int SysWork_CanSleep(void) {
    SavedSystem *system = GetSystemWork();

    if (SysWork_GetPartOfDay() == PART_OF_DAY_NIGHT && system->staysUp == 0) {
        return 1;
    }
    return 0;
}
