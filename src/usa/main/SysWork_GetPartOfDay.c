#include "../game/system_calls.h"

int SysWork_GetPartOfDay(void) {
    return Time_GetPartOfDay(SysWork_GetTime());
}
