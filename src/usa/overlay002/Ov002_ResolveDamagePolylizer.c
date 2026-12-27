#include "../game/ov002_duel.h"

struct Obj {
    u16 pad;
    u16 player:1;
    u16 index:5;
    u16 :10;
    u16 bit0:1;
    u16 bit1:1;
    u16 bit2:1;
    u16 bit3:1;
    u16 :2;
    u16 value:9;
    u16 :1;
};

extern void func_ov002_021d8814(int player, int area, int copy);
extern int Ov002_DrawCards(int player, int count);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
int Ov002_ResolveDamagePolylizer(struct Obj *self, struct Obj *other) {
    int n;
    Ov002CardWord *w;
    other->bit1 = 1;
    other->bit2 = other->bit1;
    other->bit3 = other->bit2;
    w = &data_ov002_022cf08c.players[other->player & 1].slots[other->index].card;
    if (w->player + (w->index << 1) == other->value)
        func_ov002_021d8814(other->player, other->index, other->value);
    func_ov002_021e2a4c();
    for (n = 0; n < 2; n++)
        Ov002_DrawCards(data_ov002_022cf08c.turnPlayer ^ n, 1);
    func_ov002_021e2b6c();
    return 0;
}
