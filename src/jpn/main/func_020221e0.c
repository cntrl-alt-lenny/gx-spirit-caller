#include "../game/script_state.h"

int Script_SetSharedValue(u32 index, u32 value) {
    gScriptShared.values[index] = (u16)value;
    return 1;
}
