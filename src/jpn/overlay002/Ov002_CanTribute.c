#include "../game/ov002_field.h"
#include "game/ov002_effect_cards.h"
#include "game/card_ids.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern char gOv002_Duel_SlotFlags[];
extern char gOv002_Duel_SlotActive[];

/* Whether tributingPlayer may tribute the monster in player's slot. An opposing monster needs
 * the effect of key 0x13eb (Soul Exchange) with tributingPlayer as its value. */
int Ov002_CanTribute(int tributingPlayer, int player, int slot) {
    int id = Ov002_GetSlotCardId(player, slot);
    if (id == 0) {
        return 0;
    }
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (Ov002_CountActiveCards(MASK_OF_RESTRICT) > 0) {
        return 0;
    }
    if (tributingPlayer != player) {
        if (Ov002_SlotHasEffectValue(player, slot, 0x13eb, tributingPlayer) == 0) {
            return 0;
        }
    }
    if (Ov002_SlotHasEffect(player, slot, ARCHFIEND_S_ROAR) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(player, slot, 0x12d1) != 0) {
        return 0;
    }
    /* These two cards cannot be tributed while their effect is on. */
    if (id == 0x1900 || id == 0x1aad) {
        int row = (player & 1) * (int)sizeof(Ov002Player);
        u32 flags = *(u32 *)(gOv002_Duel_SlotFlags + row + slot * (int)sizeof(Ov002Slot));
        u16 faceUp = *(u16 *)(gOv002_Duel_SlotActive + row + slot * (int)sizeof(Ov002Slot));
        if (EFFECT_ACTIVE(faceUp, flags)) {
            return 0;
        }
    }
    return 1;
}
