#include "../game/system_calls.h"

int SysWork_GetDuelist(void) {
    return SAVED_SYSTEM()->duelist;
}
