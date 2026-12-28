#include "../game/ov002_chain.h"

enum { ICON_CONTINUOUS = 4 };

extern u32 Card_GetType(int id);
extern u32 Card_GetIcon(int id);
extern int Ov002_IsTrapMonster(int player, int slot);

/* A face-up Continuous Trap, also one that is a monster now, unless flag 9 of its slot is set. */
int Ov002_FitsSlotMaliceDispersion(Ov002Effect *unusedEffect, int player, int slot) {
    u32 id = SLOT(player, slot).card.id;

    if (slot < MONSTER_SLOTS) {
        if (Ov002_IsTrapMonster(player, slot) == 0) {
            return 0;
        }
    }
    if (Card_GetType(id) != CARD_TYPE_TRAP) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return 0;
    }
    if (Card_GetIcon(id) != ICON_CONTINUOUS) {
        return 0;
    }
    return ((SLOT(player, slot).flags >> 9) & 1) == 0;
}
