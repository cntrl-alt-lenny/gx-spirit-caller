#include "../game/system_calls.h"

void SysWork_SetArea(int area) {
    SAVED_SYSTEM()->area = area;
}
