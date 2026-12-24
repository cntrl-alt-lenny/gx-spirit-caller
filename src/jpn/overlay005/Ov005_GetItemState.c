#include "../game/ov005_core.h"

u16 Ov005_GetItemState(Tree *tree, int id, u32 state) {
    u32 states = tree->states[id];

    return states & state;
}
