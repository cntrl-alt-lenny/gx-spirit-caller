#include "../game/power.h"
#include "../game/save_io.h"

void Sleep_SetDisabled(int disabled) {
    gSaveState[0].sleepDisabled = disabled;
}
