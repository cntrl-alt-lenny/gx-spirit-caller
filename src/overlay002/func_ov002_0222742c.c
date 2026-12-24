#include "game/ov002_duel.h"

struct S {
    u16 f0;
    u16 bit0 : 1;
    u16 rest : 15;
};

struct State {
    char pad[0x5a8];
    int state;
};

extern struct State data_ov002_022ce288;

extern void func_ov002_021e2b3c(void);
extern int Ov002_GetFittingSlots(void *self);
extern int Ov002_DestroySlots(int a, int b);
extern void Ov002_SendHandCardToGrave(int a, void *b, int c);
extern void func_ov002_021e2c5c(void);

int func_ov002_0222742c(struct S *self) {
    switch (data_ov002_022ce288.state) {
    case 0x80:
        func_ov002_021e2b3c();
        Ov002_DestroySlots((int)self, Ov002_GetFittingSlots(self));
        return 0x7f;
    case 0x7f: {
        int player = 1 - self->bit0;
        if (data_ov002_022cf16c.players[player & 1].handCount != 0) {
            Ov002_SendHandCardToGrave(player, data_ov002_022cf16c.players[player & 1].hand, 0);
            return 0x7f;
        }
        func_ov002_021e2c5c();
        return 0;
    }
    }
    return 0;
}
