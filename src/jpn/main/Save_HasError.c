#include "../game/save_io.h"

int Save_HasError(void) {
    return gSaveState.error;
}
