#include "../game/ov002_ai.h"

extern int  Ov002_CountOtherFaceUpMonstersWithSameId(int, int);

int Ov002_AiRepliesWithAquaChorus(Ov002Effect *effect) {
    int i;

    for (i = 0; i < MONSTER_SLOTS; i++) {
        char *row = (char *)&DUEL + (effect->player & 1) * (int)sizeof(Ov002Player) + i *
                (int)sizeof(Ov002Slot);
        if (((Ov002CardWord *)(row + 0x30))->id != 0 && *(u16 *)(row + 0x38) != 0) {
            if (Ov002_CountOtherFaceUpMonstersWithSameId(effect->player, i) > 0) {
                return 1;
            }
        }
    }
    return 0;
}
