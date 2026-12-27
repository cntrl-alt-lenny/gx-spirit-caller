#include "../game/save_io.h"

int Save_Exists(void) {
    return gSaveState.slot >= 0;
}
