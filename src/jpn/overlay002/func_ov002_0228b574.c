#include "../game/ov002_duel.h"

typedef struct { u16 id; u16 side:1; u16 slot:5; u16 rest:10; } Obj;

extern int func_ov002_021bce38(int side, int a, int b, int c);
extern int func_ov002_0228b4e4(Obj *a, Obj *b);
extern unsigned int func_0202b86c(int id);
extern int func_0202b95c(int id);
extern int func_ov002_02281494(int id, int flag);
int func_ov002_0228b574(Obj *a, Obj *b)
{
    if (b == 0) return 0;
    if (b->side == a->side) return 0;
    if (func_ov002_021bce38(1 - a->side, 0, 1, 1)) {
        if (b->id == 0x131b) return 0;
        if (func_ov002_0228b4e4(a, b)) return 1;
    }
    if (b->slot > 10) return 0;
    switch (func_0202b86c(b->id)) {
    case 2:
    case 3:
        if (b->id == 0x1322 && data_ov002_022cf08c.phase == 1) return 0;
        return 1;
    case 4: { int player; int value; u16 id; Ov002Slot *row;
        player = b->side & 1;
        row = &data_ov002_022cf08c.players[player].slots[b->slot];
        id = *(u32 *)&row->card << 3;
        id >>= 3;
        value = func_0202b95c(id);
        if (value < 3) return 1;
        player = b->side & 1;
        if (func_ov002_02281494(data_ov002_022cf08c.players[player].slots[b->slot].card.id, 1)) return 1;
        break; }
    }
    return 0;
}
