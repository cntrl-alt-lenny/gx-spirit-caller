#include "../game/script_objects.h"

int Script_ReleaseBackground(ScriptBackground *background) {
    if (background->state.pc == 0) {
        return 0;
    }
    if (background->hasData) {
        Script_UnloadBackground(background);
    }
    background->state.pc = 0;
    return 1;
}
