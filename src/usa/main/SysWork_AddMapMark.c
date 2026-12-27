#include "../game/system_calls.h"

void SysWork_AddMapMark(int place) {
    SAVED_SYSTEM()->mapMarks |= 1 << (place - 1);
}
