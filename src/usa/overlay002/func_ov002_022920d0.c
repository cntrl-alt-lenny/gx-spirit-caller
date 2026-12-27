#include "../game/ov002_ai.h"

extern int Card_GetFlipKind(int id);

int func_ov002_022920d0(Ov002Effect *effect) {
    int k;

    /* Direct bitfield reads change the generated code here. */
    for (k = 0; k < 5; k++) {
        u16 location = effect->locationFlags;
        int player = (int)(((unsigned int)(location << 31)) >> 31) & 1;
        char *row = (char *)&DUEL + player * (int)sizeof(Ov002Player);
        Ov002CardWord *card = (Ov002CardWord *)(row + 0x30 + k * (int)sizeof(Ov002Slot));
        int id = card->id;
        if (Card_GetFlipKind(id) != 0) {
            u16 secondLocation = effect->locationFlags;
            int side = (int)(((unsigned int)(secondLocation << 31)) >> 31) & 1;
            char *row2 = (char *)&DUEL + side * (int)sizeof(Ov002Player);
            if (*(u16 *)(row2 + k * (int)sizeof(Ov002Slot) + 0x38) == 0) {
                return 1;
            }
        }
    }
    return 0;
}
