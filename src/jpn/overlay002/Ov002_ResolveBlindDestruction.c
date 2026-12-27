#include "../game/ov002_duel.h"

typedef struct {
    u16 pad0;
    u16 a : 1;
    u16 b : 5;
    u16 rest : 10;
    u16 pad4;
    u16 pad6;
    u16 f8;
} Obj;

typedef struct {
    char pad[0x5a8];
    int state;
} GlobA;

extern GlobA data_ov002_022ce1a8;

extern void Ov002_RequestDieRoll(int player, int slot);
extern int Ov002_GetFittingSlots(Obj *effect);
extern int Ov002_DestroySlots(Obj *self, int v);

int Ov002_ResolveBlindDestruction(Obj *self) {
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        Ov002_RequestDieRoll(self->a, self->b);
        return 0x7f;
    case 0x7f:
        self->f8 = data_ov002_022cf08c.replyValues[0];
        Ov002_DestroySlots(self, Ov002_GetFittingSlots(self));
        return 0;
    default:
        return 0;
    }
}
