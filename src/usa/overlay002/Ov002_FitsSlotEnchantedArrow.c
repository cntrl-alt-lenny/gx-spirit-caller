#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern int Ov002_CanTargetSlot(Ov002Effect *effect, int player, int slot);

int Ov002_FitsSlotEnchantedArrow(Ov002Effect *a, u32 side, u32 slot) {
    Ov002Player *base = &gOv002_Duel.players[side & 1];
    Ov002Slot *s = &base->slots[slot];

    if (s->card.id == 0) {
        return 0;
    }
    if (side == a->player) {
        return 0;
    }
    if ((int)slot < 5 || (int)slot > FIELD_SLOT) {
        return 0;
    }
    if ((gOv002_Duel.players[side & 1].slots[slot].flags >> 9 & 1) == 0) {
        if (Card_GetType(s->card.id) == 0x17) {
            return 0;
        }
    }
    if (gOv002_Duel.players[side & 1].slots[slot].active == 0) {
        return 0;
    }
    return Ov002_CanTargetSlot(a, side, slot) != 0;
}
