#include "../game/script_state.h"

int Script_SetPath(int index, const char *path) {
    gScriptShared.paths[index] = path;
    return 1;
}
