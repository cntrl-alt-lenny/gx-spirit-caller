#include "game/system_calls.h"

extern SavedSystem data_02104f58;     /* gSave.system */

char *GetSystemWork(void) {
    return (char *)&data_02104f58;
}
