#include "../game/script_state.h"

int Script_IsOpen(Script *script) {
    return script->commands != 0;
}
