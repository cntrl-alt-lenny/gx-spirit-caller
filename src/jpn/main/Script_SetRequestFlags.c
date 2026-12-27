#include "../game/script_state.h"

int Script_SetRequestFlags(int request) {
    Script *script = &data_02194260.slots[data_02194260.current];

    script->requests |= request;
    return script->commands != 0;
}
