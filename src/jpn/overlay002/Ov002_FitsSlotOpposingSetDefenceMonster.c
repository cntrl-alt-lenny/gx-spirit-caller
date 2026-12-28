#include "../game/ov002_chain.h"

int Ov002_FitsSlotOpposingSetDefenceMonster(Ov002Effect *effect, int player, int slot) {
    u32 id = SLOT(player, slot).card.id;

    if (player != 1 - effect->player) {
        return 0;
    }
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    if (SLOT(player, slot).faceUp != 0) {
        return 0;
    }
    return SLOT(player, slot).battlePosition != 0;
}
