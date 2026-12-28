#include "../game/ov002_chain.h"

extern int Ov002_IsTrapMonster(int player, int slot);

/* Any face-down card outside the field zone, but not this card. In a monster slot it must be a Trap
 * Monster. Slot flag 9 also excludes a card. */
int Ov002_FitsSlotBaitDoll(Ov002Effect *effect, int player, int slot) {
    if (slot == FIELD_SLOT) {
        return 0;
    }
    if (slot < MONSTER_SLOTS) {
        if (Ov002_IsTrapMonster(player, slot) == 0) {
            return 0;
        }
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (SLOT(player, slot).faceUp != 0) {
        return 0;
    }
    if ((SLOT(player, slot).flags >> 9) & 1) {
        return 0;
    }
    return effect->copy != COPY(SLOT(player, slot).card);
}
