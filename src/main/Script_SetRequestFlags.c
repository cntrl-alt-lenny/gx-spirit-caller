#include "game/script_state.h"

int Script_SetRequestFlags(int request) {
    Script *script = &data_02194340.slots[data_02194340.current];

    script->requests |= request;
    return script->commands != 0;
}
