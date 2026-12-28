#include "../game/ov002_effects.h"
#include "game/ov002_effect_cards.h"

extern int Ov002_CountActiveCards(int id);
extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov002_GetSlotType(int player, int slot);

/* Monsters of the given type, on either side, that tributingPlayer may Tribute. Opposing monsters
 * must be face-up; monsters with flag bit 1 or 2 are left out. */
int Ov002_CountTributableMonstersOfType(int tributingPlayer, int type) {
    int player;
    int slot;
    int count;
    Ov002Slot *monster;
    char *row;

    count = 0;
    if (Ov002_CountActiveCards(MASK_OF_RESTRICT) > 0) {
        return 0;
    }

    for (player = 0; player < 2; player++) {
        row = ROW_BYTES(player);
        monster = &CURSOR_SLOT(row);
        for (slot = 0; slot < MONSTER_SLOTS; slot++, monster++, row += sizeof(Ov002Slot)) {
            u32 flags;

            if (monster->card.id == 0) {
                continue;
            }
            flags = CURSOR_SLOT(row).flags;
            if (((flags >> 1) | (flags >> 2)) & 1) {
                continue;
            }
            if (player != tributingPlayer && CURSOR_SLOT(row).faceUp == 0) {
                continue;
            }
            if (type != Ov002_GetSlotType(player, slot)) {
                continue;
            }
            count += Ov002_CanTribute(tributingPlayer, player, slot);
        }
    }
    return count;
}
