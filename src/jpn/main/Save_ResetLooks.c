#include "../game/save_io.h"

void Save_ResetLooks(void) {
    SAVE_STATE.data.looks = 0;
    SAVE_STATE.data.looks |= 0x21;
    SAVE_STATE.data.looks |= 0x8400;
    SAVE_STATE.data.looks |= 0x52000000;
}
