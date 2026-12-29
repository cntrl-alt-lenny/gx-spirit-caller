#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_selection.h"

int Ov002_FilterOtherHandCard(int player, int area, int unusedIndex) {
    if (player != DUEL.requestPlayer && area == HAND) {
        return PICK_TARGET_MASK;
    }
    return 0;
}
