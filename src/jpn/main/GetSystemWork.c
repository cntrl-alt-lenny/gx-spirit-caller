#include "../game/system_calls.h"

extern SavedSystem gSave_System;     /* gSave.system */

SavedSystem *GetSystemWork(void) {
    return &gSave_System;
}
