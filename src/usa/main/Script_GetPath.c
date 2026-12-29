#include "../game/script_state.h"

void *Script_GetPath(int index) {
    return (void *)gScriptShared.paths[index];
}
