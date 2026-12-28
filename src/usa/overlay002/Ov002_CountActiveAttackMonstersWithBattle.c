#include "../game/ov002_battle.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_GetBattleCardIdBeforeAliases(Ov002Slot *p);
extern int Ov002_IsBattleCardEffectEnabled(Ov002BattleCard *card);
extern Ov002Slot gOv002_SavedBattleSlots[];
extern Ov002Slot gOv002_SavedTargetSlot;

/* Count the player's monsters with this card id that are in Attack Position with their effect
 * on. While a battle is worked out, the two saved battle cards count too. */
int Ov002_CountActiveAttackMonstersWithBattle(int player, int cardId) {
    int slot;
    int count = 0;

    for (slot = 0; slot < MONSTER_SLOTS; slot++) {
        int slotCardId = Ov002_GetSlotCardId(player, slot);

        if (slotCardId == cardId && SLOT(player, slot).battlePosition == 0) {
            if (EFFECT_ACTIVE(SLOT(player, slot).faceUp, SLOT(player, slot).flags) != 0) {
                if ((DUEL.leavingSlots & (1 << (slot + (player << 4)))) == 0) {
                    count++;
                }
            }
        }
    }
    if (DUEL.flags & 1) {
        if (player == BATTLE.player &&
                cardId == Ov002_GetBattleCardIdBeforeAliases(&gOv002_SavedBattleSlots[0]) &&
                BATTLE.savedSlots[0].battlePosition == 0) {
            if (Ov002_IsBattleCardEffectEnabled(&gOv002_BattleSides[BATTLE.player]) != 0) {
                count++;
            }
        }
        if (player == BATTLE.other &&
                cardId == Ov002_GetBattleCardIdBeforeAliases(&gOv002_SavedTargetSlot) &&
                BATTLE.savedSlots[1].battlePosition == 0) {
            if (Ov002_IsBattleCardEffectEnabled(&gOv002_BattleSides[1 - BATTLE.player]) != 0) {
                count++;
            }
        }
    }
    return count;
}
