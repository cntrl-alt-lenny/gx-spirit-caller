#include "../game/ov002_ai.h"

extern int Ov002_EffectFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Card_IsFusion(int id);

int Ov002_AiUsesMetamorphosis(Ov002Effect *effect) {
    int k;

    /* Direct bitfield reads change the generated code here. */
    for (k = 0; k <= 4; k++) {
        u16 location = effect->locationFlags;
        int player = (int)(((unsigned int)(location << 31)) >> 31);
        if (Ov002_EffectFitsSlot(effect, player, k) != 0) {
            u16 secondLocation = effect->locationFlags;
            int side = (int)(((unsigned int)(secondLocation << 31)) >> 31) & 1;
            char *row = (char *)&DUEL + side * (int)sizeof(Ov002Player);
            Ov002CardWord *card = (Ov002CardWord *)(row + 0x30 + k * (int)sizeof(Ov002Slot));
            int id = card->id;
            if (Card_IsFusion(id) == 0) {
                return 1;
            }
        }
    }
    return 0;
}
