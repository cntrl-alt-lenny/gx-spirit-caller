#include "../game/system_calls.h"

extern SavedSystem data_02104e78;     /* gSave.system */

char *GetSystemWork(void) {
    return (char *)&data_02104e78;
}
