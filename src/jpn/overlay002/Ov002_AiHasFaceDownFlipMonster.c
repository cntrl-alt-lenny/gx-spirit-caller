#include "../game/ov002_ai.h"

extern int Card_GetFlipKind(int id);

/* A face-down monster with a Flip kind on the effect's own side. */
int Ov002_AiHasFaceDownFlipMonster(Ov002Effect *effect) {
    int slot;

    for (slot = 0; slot < MONSTER_SLOTS; slot++) {
        if (Card_GetFlipKind(SLOT(effect->player, slot).card.id) != 0) {
            if (SLOT(effect->player, slot).faceUp == 0) {
                return 1;
            }
        }
    }
    return 0;
}
