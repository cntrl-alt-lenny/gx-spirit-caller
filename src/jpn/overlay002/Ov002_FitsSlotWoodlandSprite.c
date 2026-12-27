#include "../game/ov002_duel.h"

typedef struct {
    char pad0[2];
    unsigned short bit0 : 1;
    unsigned short field1_5 : 5;
    unsigned short pad6 : 10;
} S021ec110;

extern int Ov002_HasAttachmentFromSlot(int sourcePlayer, int sourceSlot, int player,
        int targetSlot);
extern int func_ov002_021c22cc(int player, int index);

int Ov002_FitsSlotWoodlandSprite(S021ec110 *p, int arg1, int arg2) {
    if (arg2 < 5) {
        return 0;
    }
    if (data_ov002_022cf08c.players[arg1 & 1].slots[arg2].card.id == 0) {
        return 0;
    }
    if (Ov002_HasAttachmentFromSlot(arg1, arg2, p->bit0, p->field1_5) == 0) {
        return 0;
    }
    return func_ov002_021c22cc(arg1, arg2) != 0;
}
