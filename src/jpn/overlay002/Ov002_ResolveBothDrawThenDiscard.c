#include "../game/ov002_duel.h"

struct Obj { u16 pad; u16 player:1; u16 :15; };
struct State { char pad[0x5a8]; int state; int count; };
extern struct State data_ov002_022ce1a8;

extern int Ov002_DrawCards(int player, int count);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern void Ov002_RequestDiscard(int player, int count, int monstersOnly, int opposingEffect);
int Ov002_ResolveBothDrawThenDiscard(struct Obj *self) {
    int player = data_ov002_022cf08c.turnPlayer ^ data_ov002_022ce1a8.count;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        Ov002_DrawCards(self->player, 1);
        Ov002_DrawCards(1 - self->player, 1);
        return 0x7f;
    case 0x7f:
        data_ov002_022ce1a8.count = 0;
        func_ov002_021e2a4c();
        return 0x7e;
    case 0x7e:
        Ov002_RequestDiscard(player, 1, 0, player != self->player);
        return 0x7d;
    case 0x7d:
        if (++data_ov002_022ce1a8.count < 2) return 0x7e;
        func_ov002_021e2b6c();
        return 0;
    }
    return 0;
}
