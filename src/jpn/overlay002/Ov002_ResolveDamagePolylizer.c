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

extern void Ov002_DisableSlotCopyAndShowNegation(int player, int area, int copy);
extern int Ov002_DrawCards(int player, int count);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
int Ov002_ResolveDamagePolylizer(struct Obj *self, struct Obj *other) {
    int n;
    Ov002CardWord *w;
    other->bit1 = 1;
    other->bit2 = other->bit1;
    other->bit3 = other->bit2;
    w = &gOv002_Duel.players[other->player & 1].slots[other->index].card;
    if (w->player + (w->index << 1) == other->value)
        Ov002_DisableSlotCopyAndShowNegation(other->player, other->index, other->value);
    Ov002_BeginEventGroup();
    for (n = 0; n < 2; n++)
        Ov002_DrawCards(gOv002_Duel.turnPlayer ^ n, 1);
    Ov002_EndEventGroup();
    return 0;
}
