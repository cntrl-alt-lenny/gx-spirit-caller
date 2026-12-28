#include "../game/ov002_effect_steps.h"

extern int Ov002_CanSlotGoToGrave(int player, int index);
extern int Ov002_SlotHasAttribute(int player, int slot, int bit);
extern int Ov002_SlotMatchesCardId(int player, int slot, int cardId);
extern unsigned int Card_GetType(int id);
extern int Card_IsRoid(int id);
extern int Card_IsChrysalis(int card);

/* Whether the effect can pick the slot: an own face-up monster that passes its card's rule. */
int Ov002_FitsSlotOwnFaceUpMonsterByRule(Ov002Effect *effect, int player, int slot) {
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (effect->player != player) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return 0;
    }
    switch (effect->id) {
    case 0x17e1:
        if (Ov002_CanSlotGoToGrave(player, slot) == 0) {
            return 0;
        }
        {
            Ov002Slot *own = &SLOT(player, slot);
            if (COPY(own->card) == effect->copy) {
                return 0;
            }
        }
        return Ov002_SlotHasAttribute(player, slot, 4);
    case TRICKYS_MAGIC_4:
        if (Ov002_CanSlotGoToGrave(player, slot) == 0) {
            return 0;
        }
        return Ov002_SlotMatchesCardId(player, slot, THE_TRICKY);
    case 0x1938:
        if (Ov002_GetSlotType(player, slot) != 15) {
            return 0;
        }
        /* once a card is chosen, the monster must be able to be equipped with it */
        if (effect->targets[0] != 0) {
            Ov002Effect equip;
            int *words = (int *)&equip;
            words[0] = 0;
            words[1] = 0;
            words[2] = 0;
            words[3] = 0;
            words[4] = 0;
            words[5] = 0;
            equip.player = (u16)player;
            equip.slot = HAND;
            equip.id = effect->targets[0];
            equip.copy = effect->targets[1];
            equip.category = 0;
            if (Ov002_MeetsEquipRules(&equip, player, slot) != 1) {
                return 0;
            }
        }
        return 1;
    case ROLL_OUT:
        if (effect->choiceCount) {
            Ov002Effect equip;
            int *words = (int *)&equip;
            words[0] = 0;
            words[1] = 0;
            words[2] = 0;
            words[3] = 0;
            words[4] = 0;
            words[5] = 0;
            equip.player = (u16)player;
            equip.slot = HAND;
            equip.id = DUEL.records[effect->targets[1]].id;
            equip.copy = effect->targets[1];
            equip.category = 0;
            if (Ov002_MeetsEquipRules(&equip, player, slot) != 1) {
                return 0;
            }
        }
        return 1;
    case SUPERCHARGE:
        if (Card_GetType(SLOT(player, slot).card.id) == 7) {
            if (Card_IsRoid(Ov002_GetSlotCardId(player, slot)) != 0) {
                return 1;
            }
        }
        return 0;
    case CONTACT:
        return Card_IsChrysalis(Ov002_GetSlotCardId(player, slot));
    }
    return 1;
}
