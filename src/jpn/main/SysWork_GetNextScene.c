#include "../game/system_calls.h"

int SysWork_GetNextScene(void) {
    return SAVED_SYSTEM()->event.nextScene;
}
