#include "../game/ov002_battle.h"
#include "../game/ov002_turn.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_GetBattleCardIdBeforeAliases(Ov002Slot *p);
extern int Ov002_IsBattleCardEffectEnabled(Ov002BattleCard *p);

/* The player's face-up monsters of this id whose effect works and which are not leaving the field.
 * While a battle is worked out, the saved attacker and target count as well. */
int Ov002_CountActiveMonstersOfIncludingBattle(int player, int id) {
    int slot;
    int count = 0;

    for (slot = 0; slot < MONSTER_SLOTS; slot++) {
        int slotId = Ov002_GetSlotCardId(player, slot);

        if (slotId == id) {
            u32 flags = SLOT(player, slot).flags;
            u16 faceUp = SLOT(player, slot).faceUp;

            if (EFFECT_ACTIVE(faceUp, flags) != 0) {
                if ((TURN.leavingSlots & (1 << ((player << 4) + slot))) == 0) {
                    count++;
                }
            }
        }
    }
    if (TURN.flags & 1) {
        if (player == BATTLE.player &&
                id == Ov002_GetBattleCardIdBeforeAliases(&BATTLE.savedSlots[0])) {
            if (Ov002_IsBattleCardEffectEnabled(&BATTLE.sides[BATTLE.player]) != 0) {
                count++;
            }
        }
        if (player == BATTLE.other &&
                id == Ov002_GetBattleCardIdBeforeAliases(&BATTLE.savedSlots[1])) {
            if (Ov002_IsBattleCardEffectEnabled(&BATTLE.sides[1 - BATTLE.player]) != 0) {
                count++;
            }
        }
    }
    return count;
}
