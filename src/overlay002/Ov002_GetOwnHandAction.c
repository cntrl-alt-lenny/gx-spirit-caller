#include "ov002_core.h"

/* A selection filter: any card in the hand of the current effect's player may be picked. */
int Ov002_GetOwnHandAction(int player, int area, int unusedIndex) {
    struct Ov002Self *p = *(struct Ov002Self **)(gOv002_Chain + 1164);
    if (player == p->b0 && area == 11) return 2048;
    return 0;
}
