#include "../game/ov002_duel.h"

struct S7f08 {
    unsigned short f0;
    unsigned short side : 1;
    unsigned short idx : 5;
    unsigned short type : 6;
    unsigned short rest : 4;
};

struct G288 {
    char pad[0x5b4];
    int state;
};

extern struct G288 data_ov002_022ce1a8;

extern int Ov002_RemoveSlotsFromPlay(struct S7f08 *self, unsigned int mask, int c);
extern void func_ov002_021d7b98(int side, int b);

int Ov002_StartCardOfSanctity(struct S7f08 *self) {
    if (self->type == 0x23) return 1;
    switch (data_ov002_022ce1a8.state) {
    case 0: {
        int sh = self->side << 4;
        Ov002_RemoveSlotsFromPlay(self, ~(1 << (sh + self->idx)) & (0xffff << sh), 0);
        data_ov002_022ce1a8.state++;
        return 0;
    }
    case 1:
        if (data_ov002_022cf08c.players[self->side & 1].handCount != 0) {
            func_ov002_021d7b98(self->side, 0);
            return 0;
        }
        data_ov002_022ce1a8.state++;
        return 0;
    }
    return 1;
}
