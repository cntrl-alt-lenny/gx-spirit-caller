#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

static inline Ov002Slot *getEntry(int player, int slot) {
    return &gOv002_Duel.players[player & 1].slots[slot];
}

int Ov002_FitsSlotOtherCardInColumn(Ov002Effect *effect, int player, int slot) {
    if (getEntry(player, slot)->card.id == 0) {
        return 0;
    }
    if (slot >= FIELD_SLOT) {
        return 0;
    }
    if (getEntry(player, slot)->card.index * 2 + getEntry(player, slot)->card.player == effect->copy) {
        return 0;
    }
    if (player == effect->player) {
        return slot % MONSTER_SLOTS == effect->slot % MONSTER_SLOTS;
    }
    return slot % MONSTER_SLOTS == LAST_MONSTER_SLOT - effect->slot % MONSTER_SLOTS;
}
