#include "../game/script_state.h"

int Script_CountFrame(void) {
    gScriptShared.frame++;
    return 1;
}
