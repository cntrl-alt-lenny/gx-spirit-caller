#include "../game/ov002_effect_steps.h"

extern char gOv002_Duel_SlotActive[];
extern char gOv002_Duel_SlotFlags[];
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountActiveCards(int id);

/* ov002_decision_cards.h has this, but it cannot be included with ov002_effect_steps.h. */
enum { LORD_OF_D = 0x128b };

/* Whether the effect may target the card in a slot. Face-down cards, and any card while a slot is
 * rechecked, are always allowed; some face-up monsters are protected. */
int Ov002_CanTargetSlot(Ov002Effect *effect, int player, int slot) {
    int row = (player & 1) * (int)sizeof(Ov002Player);
    int offset = slot * (int)sizeof(Ov002Slot);
    int id;
    {
        char *base = (char *)&DUEL + row;
        char *cards = base + 0x30;
        if (((Ov002CardWord *)(cards + offset))->id == 0) return 0;
    }
    if (*(u16 *)(gOv002_Duel_SlotActive + row + offset) == 0) return 1;
    if (EFFECTS.recheckingSlot != 0) return 1;
    if (slot <= LAST_MONSTER_SLOT) {
        if (!((*(u32 *)(gOv002_Duel_SlotFlags + row + offset) >> 6) & 1)) {
            id = Ov002_GetSlotCardId(player, slot);
            switch (id) {
            case OBELISK_THE_TORMENTOR:
            case SLIFER_THE_SKY_DRAGON:
            case THE_WINGED_DRAGON_OF_RA:
                return 0;
            }
        }
        if (Ov002_GetSlotType(player, slot) == 1) { /* type 1: Dragon */
            if (Ov002_CountActiveCards(LORD_OF_D) != 0) return 0;
            if (Ov002_CountActiveCardsOf(1 - effect->player, 0x1879, -1) != 0) return 0;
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
