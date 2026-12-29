#include "../game/power.h"
#include "../game/save_io.h"

int Sleep_IsDisabled(void) {
    return gSaveState[0].sleepDisabled;
}
