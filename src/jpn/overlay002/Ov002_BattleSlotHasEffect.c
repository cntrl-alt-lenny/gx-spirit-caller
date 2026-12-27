#include "../game/ov002_effects.h"

int Ov002_BattleSlotHasEffect(int player, int slot, int effectId) {
    int battleSide = (player == BATTLE.player && slot == BATTLE.slot) ? 0 : 1;
    unsigned short head = SAVED_CHAIN(battleSide);

    return Ov002_FindEffectNode(head, effectId) != 0;
}
