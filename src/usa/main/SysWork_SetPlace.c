#include "../game/system_calls.h"

void SysWork_SetPlace(u32 place) {
    SAVED_SYSTEM()->place = place;
}
