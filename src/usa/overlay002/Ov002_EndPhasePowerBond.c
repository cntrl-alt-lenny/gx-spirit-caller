#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern void Ov002_QueueShowCardEffect(int player, int cardId);
extern int Ov002_QueueLoseLifePointsByEffect(int side, int amount, int check, int card);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);

int Ov002_EndPhasePowerBond(int player) {
    int damage;
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, POWER_BOND) == 0) {
        return 1;
    }
    damage = Ov002_GetSlotEffectValue(player, PLAYER_EFFECTS, POWER_BOND);
    Ov002_QueueShowCardEffect(player, POWER_BOND);
    Ov002_QueueLoseLifePointsByEffect(player, damage, 0, POWER_BOND);
    Ov002_QueueRemoveSlotEffect(player, PLAYER_EFFECTS, POWER_BOND, 0);
    return 0;
}
