#include "../game/system_calls.h"

void SysWork_SetDuelist(int duelist) {
    SAVED_SYSTEM()->duelist = duelist;
}
