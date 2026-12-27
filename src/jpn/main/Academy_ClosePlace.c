#include "../game/system_calls.h"

void Academy_ClosePlace(int place) {
    SAVED_SYSTEM()->places &= ~(1 << (place - FIRST_ACADEMY_PLACE));
}
