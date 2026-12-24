#include "../game/ov002_duel.h"

typedef struct {
    u16 pad0;
    u16 side : 1;
    u16 rest2 : 15;
    u16 pad4;
    u16 lo6 : 8;
    u16 hi6 : 8;
    u16 w8;
} Obj;

extern int Ov002_GetSlotAttack(int, int);

int Ov002_FitsSlotWidespreadRuin(Obj *p, int a, int b) {
    if (b >= 5) {
        return 0;
    }
    if (a == p->side) {
        return 0;
    }
    if (data_ov002_022cf08c.players[a & 1].slots[b].card.id == 0) {
        return 0;
    }
    if (data_ov002_022cf08c.players[a & 1].slots[b].active == 0) {
        return 0;
    }
    if (data_ov002_022cf08c.players[a & 1].slots[b].value != 0) {
        return 0;
    }
    if (p->hi6 != 0) {
        return p->w8 == Ov002_GetSlotAttack(a, b);
    }
    return 1;
}
