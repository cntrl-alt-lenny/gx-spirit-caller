#include "../game/system_calls.h"

void SysWork_RemoveMapMark(int place) {
    SAVED_SYSTEM()->mapMarks &= ~(1 << (place - 1));
}
