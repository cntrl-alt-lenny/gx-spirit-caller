#include "../game/ov002_duel.h"

struct Obj { u16 pad; u16 player:1; u16 :15; };
struct State { char pad[0x5a8]; int state; int count; };
extern struct State gOv002_Chain;

extern int Ov002_DrawCards(int player, int count);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_RequestDiscard(int player, int count, int monstersOnly, int opposingEffect);
int Ov002_ResolveBothDrawThenDiscard(struct Obj *self) {
    int player = gOv002_Duel.turnPlayer ^ gOv002_Chain.count;
    switch (gOv002_Chain.state) {
    case 0x80:
        Ov002_DrawCards(self->player, 1);
        Ov002_DrawCards(1 - self->player, 1);
        return 0x7f;
    case 0x7f:
        gOv002_Chain.count = 0;
        Ov002_BeginEventGroup();
        return 0x7e;
    case 0x7e:
        Ov002_RequestDiscard(player, 1, 0, player != self->player);
        return 0x7d;
    case 0x7d:
        if (++gOv002_Chain.count < 2) return 0x7e;
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
