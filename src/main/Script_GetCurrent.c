#include "game/script_state.h"

Script *Script_GetCurrent(void) {
    return &data_02194340.slots[data_02194340.current];
}
