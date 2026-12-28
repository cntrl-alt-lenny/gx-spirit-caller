#include "../game/system_work.h"
extern int SysWork_GetPartOfDay(void);

int SysWork_CanSleep(void) {
    SavedSystem *system = GetSystemWork();
    if (SysWork_GetPartOfDay() != 2) {
        goto ret0;
    }
    if (system->staysUp == 0) {
        return 1;
    }
ret0:
    return 0;
}
