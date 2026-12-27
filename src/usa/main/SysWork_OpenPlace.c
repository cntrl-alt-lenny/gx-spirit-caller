#include "../game/system_calls.h"

void SysWork_OpenPlace(int place) {
    SAVED_SYSTEM()->places |= 1 << (place - FIRST_ACADEMY_PLACE);
}
