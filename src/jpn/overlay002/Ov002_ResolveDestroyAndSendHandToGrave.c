#include "../game/ov002_duel.h"

struct S {
    u16 f0;
    u16 bit0 : 1;
    u16 rest : 15;
};

struct State {
    char pad[0x5a8];
    int state;
};

extern struct State data_ov002_022ce1a8;

extern void func_ov002_021e2a4c(void);
extern int Ov002_GetFittingSlots(void *effect);
extern int Ov002_DestroySlots(int a, int b);
extern void Ov002_SendHandCardToGrave(int player, void *card, int flags);
extern void func_ov002_021e2b6c(void);

int Ov002_ResolveDestroyAndSendHandToGrave(struct S *self) {
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        func_ov002_021e2a4c();
        Ov002_DestroySlots((int)self, Ov002_GetFittingSlots(self));
        return 0x7f;
    case 0x7f: {
        int player = 1 - self->bit0;
        if (data_ov002_022cf08c.players[player & 1].handCount != 0) {
            Ov002_SendHandCardToGrave(player, data_ov002_022cf08c.players[player & 1].hand, 0);
            return 0x7f;
        }
        func_ov002_021e2b6c();
        return 0;
    }
    }
    return 0;
}
