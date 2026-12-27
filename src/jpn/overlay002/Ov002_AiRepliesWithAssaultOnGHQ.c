#include "../game/ov002_ai.h"

extern int Card_GetFlipKind(int id);

int Ov002_AiRepliesWithAssaultOnGHQ(Ov002Effect *effect) {
    int k;
    int off;

    for (off = k = 0; k < 5; k++) {
        char *row = (char *)&DUEL + (effect->player & 1) * (int)sizeof(Ov002Player) + off;
        Ov002CardWord *slotp = (Ov002CardWord *)(row + 0x30);
        int id = slotp->id;
        if (*(u16 *)(row + 0x38) != 0) {
            if (Card_GetFlipKind(id) != 0) {
                return 1;
            }
        }
        off += sizeof(Ov002Slot);
    }
    return 0;
}
