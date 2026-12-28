#include "game/ov002_decision_cards.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_effects.h"

extern int Card_IsMonster(int id);
extern int Card_IsDestinyHero(int id);
extern int Ov002_CountEffectiveSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_GetSpellTrapThreatClass(Ov002Effect *effect);
extern int Ov002_IsTrapMonster(int player, int slot);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CountActiveMonstersWithFlag18Of(int player, int cardId);

/* Whether the effect `card` may destroy the card in the slot. `check` also asks for Heart of Clear
 * Water, which protects the monster it is linked to. */
int Ov002_CanEffectDestroySlot(Ov002Effect *card, int side, int slot, int check) {
    int id;
    int fromSpellOrTrap = 1;
    int row, column;
    int fromBackRow = 0;

    if (card->slot >= FIRST_BACK_ROW && card->slot <= FIELD_SLOT) {
        fromBackRow = 1;
    }
    if (fromBackRow == 0) {
        if (Card_IsMonster(card->id) != 0) {
            fromSpellOrTrap = 0;
        }
    }
    if (card->id == 0) {
        return 1;
    }
    row = PLAYER_OFFSET(side);
    column = SLOT_OFFSET(slot);
    if (*(u16 *)(gOv002_Duel_SlotActive + row + column) != 0) {
        id = Ov002_GetSlotCardId(side, slot);
        switch (id) {
        case FUSION_SWORD_MURASAME_BLADE:
            if (!((*(u32 *)(gOv002_Duel_SlotFlags + row + column) >> 6) & 1)) {
                if (slot >= FIRST_BACK_ROW) {
                    if (Ov002_GetEquippedSlot(side, slot) != NO_LINK) {
                        return 0;
                    }
                }
            }
            break;
        case EXODIA_NECROSS:
            if (!((*(u32 *)(gOv002_Duel_SlotFlags + row + column) >> 6) & 1)) {
                if (slot <= LAST_MONSTER_SLOT && fromSpellOrTrap != 0) {
                    return 0;
                }
            }
            break;
        }
        if (Ov002_SlotHasEffect(side, slot, VEHICROID_CONNECTION_ZONE) != 0) {
            return 0;
        }
        if (check != 0 && slot <= LAST_MONSTER_SLOT) {
            if (Ov002_CountEffectiveSlotLinksById(side, slot, HEART_OF_CLEAR_WATER) != 0) {
                int threat = Ov002_GetSpellTrapThreatClass(card);

                if (Ov002_IsTrapMonster(side, slot) == 0 || threat == 0 || (threat & 2)) {
                    return 0;
                }
            }
        }
        if (Card_IsDestinyHero(id) != 0) {
            if (Ov002_CountActiveMonstersWithFlag18Of(side, DESTINY_HERO_DREADMASTER) != 0) {
                return 0;
            }
        }
    } else {
        if (slot >= FIRST_BACK_ROW) {
            if (Ov002_SlotHasEffect(0, PLAYER_EFFECTS, 0x153c) != 0) {
                return 0;
            }
        }
    }
    return 1;
}
