#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"

enum { CREATURE_SWAP = 0x142a };

extern int Ov002_CanChangeControl(int self, int idx, int id);
extern int Ov002_IsUnaffectedBySpell(int player, int slot, int opposingEffect);

int Ov002_FilterControlExchangeMonster(int player,int area, int index) {
    int slot = area + index;
    if (player != DUEL.requestPlayer) {
        return 0;
    }
    if (slot > LAST_MONSTER_SLOT) {
        return 0;
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (Ov002_CanChangeControl(player, slot, CREATURE_SWAP) == 0) {
        return 0;
    }
    if (Ov002_IsUnaffectedBySpell(player, slot, player != DUEL.requestValues[1]) != 0) {
        return 0;
    }
    return PICK_TARGET_MASK;
}
