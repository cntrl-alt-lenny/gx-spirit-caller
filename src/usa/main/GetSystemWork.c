#include "../game/system_calls.h"

extern SavedSystem gSave_System;     /* gSave.system */

char *GetSystemWork(void) {
    return (char *)&gSave_System;
}
