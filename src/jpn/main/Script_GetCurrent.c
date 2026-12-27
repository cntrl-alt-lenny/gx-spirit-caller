#include "../game/script_state.h"

Script *Script_GetCurrent(void) {
    return &data_02194260.slots[data_02194260.current];
}
