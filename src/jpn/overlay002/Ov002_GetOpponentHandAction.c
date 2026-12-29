#include "../game/ov002_chain_state.h"
#include "../game/ov002_selection.h"

/* A selection filter: any card in the other player's hand may be picked. */
int Ov002_GetOpponentHandAction(int player, int area, int unusedIndex) {
    if (player != gOv002_Chain.effect->player) {
        if (area == 0xb) {
            return 0x800;
        }
    }
    return 0;
}
