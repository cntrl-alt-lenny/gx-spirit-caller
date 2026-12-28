#include "../game/ov002_ai.h"

extern int Ov002_CountOtherFaceUpMonstersWithSameId(int player, int slot);

/* A face-up own monster shares its name with another face-up monster, on either side. */
int Ov002_AiRepliesWithAquaChorus(Ov002Effect *effect) {
    int slot;

    for (slot = 0; slot < MONSTER_SLOTS; slot++) {
        if (SLOT(effect->player, slot).card.id != 0 && SLOT(effect->player, slot).faceUp != 0) {
            if (Ov002_CountOtherFaceUpMonstersWithSameId(effect->player, slot) > 0) {
                return 1;
            }
        }
    }
    return 0;
}
