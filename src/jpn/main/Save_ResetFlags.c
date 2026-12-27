#include "../game/save_io.h"

void Save_ResetFlags(void) {
    gSaveState.data.looks = 0;
    gSaveState.data.looks |= 0x21;
    gSaveState.data.looks |= 0x8400;
    gSaveState.data.looks |= 0x52000000;
}
