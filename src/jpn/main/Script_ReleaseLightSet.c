#include "../game/script_objects.h"

int Script_ReleaseLightSet(ScriptLightSet *lights) {
    if (lights->state.pc == 0) {
        return 0;
    }
    lights->state.pc = 0;
    return 1;
}
