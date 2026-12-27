#include "game/ov002_duel.h"

typedef struct {
    unsigned short id;
    unsigned short side : 1;
    unsigned short rest : 15;
    unsigned short flags : 2;
    unsigned short blocked : 1;
} Obj;
struct State { char pad[0x5a8]; int mode; };
extern struct State data_ov002_022ce288;

extern void Ov002_DiscardHandCard(int side, int arg1, int arg2);
extern int Ov002_DrawCards(int player, int count);
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
int Ov002_ResolveMorphingJar(Obj *self) {
    int side;
    if (self->blocked) return 0;
    switch (data_ov002_022ce288.mode) {
    case 0x80:
        side = self->side;
        if (data_ov002_022cf16c.players[side & 1].handCount == 0) return 0x7f;
        Ov002_DiscardHandCard(side, 0, 0);
        return 0x80;
    case 0x7f:
        side = 1 - self->side;
        if (data_ov002_022cf16c.players[side & 1].handCount == 0) return 0x7e;
        Ov002_DiscardHandCard(side, 0, 1);
        return 0x7f;
    case 0x7e:
        func_ov002_021e2b3c();
        Ov002_DrawCards(self->side, 5);
        return 0x7d;
    case 0x7d:
        Ov002_DrawCards(1 - self->side, 5);
        func_ov002_021e2c5c();
        return 0x7c;
    }
    return 0;
}
