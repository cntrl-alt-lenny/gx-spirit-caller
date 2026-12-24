#include "ov002_core.h"

struct CdBit13 {
    unsigned id : 13;
};

int Ov002_CountFieldCardsIncludingBattle(int player) {
    char *p = (char *)data_ov002_022cf16c + (player & 1) * 0x868 + 0x30;
    int count = 0;
    int i;

    for (i = 0; i <= 10; i++) {
        if (((struct Ov002Slot *)p)->id != 0)
            count++;
        p += 0x14;
    }

    if (!(D016C->f_d0 & 1))
        goto ret;
    if (player == *(int *)(gOv002_Battle + 0) &&
        ((struct CdBit13 *)(gOv002_Battle + 0xc4))->id != 0)
        count += 1;
    if (player != *(int *)(gOv002_Battle + 4))
        goto ret;
    if (((struct CdBit13 *)(gOv002_Battle + 0xd8))->id != 0)
        count += 1;
ret:
    return count;
}
