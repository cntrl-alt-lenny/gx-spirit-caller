#include "../game/save_io.h"

int Save_Exists(void) {
    return SAVE_STATE.slot >= 0;
}
