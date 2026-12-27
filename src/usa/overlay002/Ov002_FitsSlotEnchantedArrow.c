#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct Hdr {
    u16 w0;
    u16 side : 1;
    u16 rest : 15;
};

extern int Card_GetType(int id);
extern int func_ov002_021c1e10(void *card, int side, int slot);

int Ov002_FitsSlotEnchantedArrow(struct Hdr *a, u32 side, u32 slot) {
    Ov002Player *base = &data_ov002_022cf08c.players[side & 1];
    Ov002Slot *s = &base->slots[slot];

    if (s->card.id == 0) {
        return 0;
    }
    if (side == a->side) {
        return 0;
    }
    if ((int)slot < 5 || (int)slot > FIELD_SLOT) {
        return 0;
    }
    if ((data_ov002_022cf08c.players[side & 1].slots[slot].flags >> 9 & 1) == 0) {
        if (Card_GetType(s->card.id) == 0x17) {
            return 0;
        }
    }
    if (data_ov002_022cf08c.players[side & 1].slots[slot].active == 0) {
        return 0;
    }
    return func_ov002_021c1e10(a, side, slot) != 0;
}
