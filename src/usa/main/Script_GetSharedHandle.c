#include "../game/script_state.h"

void *Script_GetSharedHandle(int index) {
    return (void *)gScriptShared.paths[index];
}
