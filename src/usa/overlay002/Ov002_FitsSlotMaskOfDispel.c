#include "../game/ov002_field.h"

extern unsigned int Card_GetType(int id);

int Ov002_FitsSlotMaskOfDispel(Ov002Effect *effect, int player, int slot) {
    int id;

    if (slot < MONSTER_SLOTS || slot > 10) {
        return 0;
    }
    id = SLOT(player, slot).card.id;
    if (id == 0) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return 0;
    }
    if (Card_GetType(id) == 23) {
        return 0;
    }

    return effect->copy != COPY(SLOT(player, slot).card);
}

