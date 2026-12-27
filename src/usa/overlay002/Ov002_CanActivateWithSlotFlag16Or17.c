#include "../game/ov002_duel.h"

struct Obj { unsigned short u0; unsigned short flag0 : 1, k5 : 5, : 10; };
int Ov002_CanActivateWithSlotFlag16Or17(struct Obj *card) {
    int flag0 = card->flag0 & 1;
    int k5 = card->k5;
    unsigned v = data_ov002_022cf08c.players[flag0].slots[k5].flags;
    if ((v >> 16) & 1) goto yes;
    if (!((v >> 17) & 1)) goto no;
yes:
    return 1;
no:
    return 0;
}
