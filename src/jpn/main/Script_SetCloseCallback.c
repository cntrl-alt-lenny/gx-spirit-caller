#include "../game/script_state.h"

int Script_SetCloseCallback(Script *script, void (*callback)(), void *arg) {
    script->callback = callback;
    script->arg = arg;
    return 1;
}
