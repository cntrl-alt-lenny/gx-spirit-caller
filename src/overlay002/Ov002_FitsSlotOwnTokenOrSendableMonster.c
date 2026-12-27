#include "game/ov002_duel.h"

typedef struct {
    char pad0[2];
    unsigned short bit0 : 1;
    unsigned short pad1 : 15;
} S021efa38;

extern int Card_IsToken(int id);
extern int func_ov002_021c23ac(int player, int index);

int Ov002_FitsSlotOwnTokenOrSendableMonster(S021efa38 *p, int arg1, int arg2) {
    int field;
    if (p->bit0 != arg1) {
        return 0;
    }
    if (arg2 >= 5) {
        return 0;
    }
    field = data_ov002_022cf16c.players[arg1 & 1].slots[arg2].card.id;
    if (field == 0) {
        return 0;
    }
    if (Card_IsToken(field) != 0) {
        return 1;
    }
    return func_ov002_021c23ac(arg1, arg2) != 0;
}
