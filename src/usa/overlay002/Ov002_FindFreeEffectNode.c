#include "../game/ov002_effects.h"

int Ov002_FindFreeEffectNode(int unused) {
    int index = 1;

    if (DUEL.nodes[1].kind == 0) {
        return 1;
    }
    do {
        ++index;
    } while (DUEL.nodes[index].kind != 0);
    return index;
}
