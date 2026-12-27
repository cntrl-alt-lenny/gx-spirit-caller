#include "../game/script_state.h"

int Script_GetSharedValue(int index) {
    return gScriptShared.values[index];
}
