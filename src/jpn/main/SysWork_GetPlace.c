#include "../game/system_calls.h"

int SysWork_GetPlace(void) {
    return SAVED_SYSTEM()->place;
}
