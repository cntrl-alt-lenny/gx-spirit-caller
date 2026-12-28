#include "../game/ov002_field.h"
#include "../game/ov002_effect.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_IsMonster(int id);
extern int Card_GetMaxCounters(int card);
extern int Ov002_GetSlotSpellCounterCount(int player, int slot);

/* A face-up card with flag bit 6 clear and room for another counter. Monsters must be in a
 * monster zone and other cards outside one. Flag bits 1 and 2 are not tested. */
int Ov002_FitsSlotSpellCounterCapacity(Ov002Effect *unusedEffect, int player, int slot) {
    int id = Ov002_GetSlotCardId(player, slot);
    int count, max;

    if (id == 0) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return 0;
    }
    if ((SLOT(player, slot).flags >> 6) & 1) {
        return 0;
    }
    if (Card_IsMonster(id)) {
        if (slot >= MONSTER_SLOTS) {
            return 0;
        }
    }
    if (!Card_IsMonster(id)) {
        if (slot < MONSTER_SLOTS) {
            return 0;
        }
    }

    count = Ov002_GetSlotSpellCounterCount(player, slot);
    max = Card_GetMaxCounters(id);
    return (count < max) ? 1 : 0;
}
