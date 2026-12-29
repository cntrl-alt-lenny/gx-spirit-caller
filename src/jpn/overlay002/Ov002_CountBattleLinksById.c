#include "../game/ov002_effects.h"
#include "../game/ov002_slot_effects.h"

int Ov002_CountBattleLinksById(int player, int slot, int sourceId) {
    int battleSide = (player == BATTLE.player && slot == BATTLE.slot) ? 0 : 1;
    unsigned short head = SAVED_CHAIN(battleSide);

    return Ov002_CountMatchingLinks(player, head, sourceId, 0, 0, 0);
}
