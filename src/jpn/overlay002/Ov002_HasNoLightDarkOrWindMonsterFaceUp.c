#include "../game/ov002_effects.h"

extern unsigned int Ov002_GetSlotAttributeMask(unsigned int player, unsigned int slot);

/* No face-up LIGHT, DARK or WIND monster on the player's side. */
int Ov002_HasNoLightDarkOrWindMonsterFaceUp(int player) {
    int i;
    Ov002CardWord *card;
    char *row = ROW_BYTES(player);
    card = &CURSOR_SLOT(row).card;
    for (i = 0; i < MONSTER_SLOTS;
            i++, card = (Ov002CardWord *)((char *)card + sizeof(Ov002Slot)),
            row += sizeof(Ov002Slot)) {
        if (card->id != 0 && CURSOR_SLOT(row).faceUp != 0) {
            if (Ov002_GetSlotAttributeMask(player, i) &
                    ((1 << ATTR_LIGHT) | (1 << ATTR_DARK) | (1 << ATTR_WIND))) {
                return 0;
            }
        }
    }
    return 1;
}
