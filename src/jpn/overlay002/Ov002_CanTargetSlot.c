#include "game/ov002_decision_cards.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_field_counts.h"

/* Whether the effect may target the card in a slot. Face-down cards, and any card while a slot is
 * rechecked, are always allowed; some face-up monsters are protected. */
int Ov002_CanTargetSlot(Ov002Effect *effect, int player, int slot) {
    int row = (player & 1) * (int)sizeof(Ov002Player);
    int offset = slot * (int)sizeof(Ov002Slot);
    int id;
    {
        char *base = (char *)&DUEL + row;
        char *cards = base + 0x30;
        if (((Ov002CardWord *)(cards + offset))->id == 0) {
            return 0;
        }
    }
    if (ACTIVE(row, slot) == 0) {
        return 1;
    }
    if (EFFECTS.recheckingSlot != 0) {
        return 1;
    }
    if (slot <= LAST_MONSTER_SLOT) {
        if (!((FLAGS(row, slot) >> 6) & 1)) {
            id = Ov002_GetSlotCardId(player, slot);
            switch (id) {
            case OBELISK_THE_TORMENTOR:
            case SLIFER_THE_SKY_DRAGON:
            case THE_WINGED_DRAGON_OF_RA:
                return 0;
            }
        }
        if (Ov002_GetSlotType(player, slot) == 1) { /* type 1: Dragon */
            if (Ov002_CountActiveCards(LORD_OF_D) != 0) {
                return 0;
            }
            if (Ov002_CountActiveCardsOf(1 - effect->player, 0x1879, -1) != 0) {
                return 0;
            }
        }
        if (Ov002_CountActiveCardsOf(1 - effect->player, 0x17dc, -1) != 0) {
            id = Ov002_GetSlotCardId(player, slot);
            switch (id) {
            case HORUS_THE_BLACK_FLAME_DRAGON_LV4:
            case HORUS_THE_BLACK_FLAME_DRAGON_LV6:
            case HORUS_THE_BLACK_FLAME_DRAGON_LV8:
                return 0;
            }
        }
    }
    return 1;
}
