#include "../game/script_objects.h"
#include "../game/script_state.h"

Script *Script_GetCurrent(void) {
    return &gScriptPlayer.slots[gScriptPlayer.current];
}
