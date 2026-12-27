#include "../game/system_calls.h"

void SysWork_ClearMusic(void) {
    SAVED_SYSTEM()->mapMusic = 0;
}
