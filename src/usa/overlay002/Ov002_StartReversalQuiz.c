#include "../game/ov002_duel.h"

struct Self {
    unsigned short f0;
    unsigned short side : 1;
    unsigned short idx : 5;
    unsigned short type : 6;
    unsigned short rest : 4;
};
struct State { char pad[0x5b4]; int state; };
extern struct State data_ov002_022ce1a8;

extern void Ov002_SendSlotsWithoutSourceId(unsigned short *p, int arg1);
extern void func_ov002_021d7b50(void *arg0, int arg1);
int Ov002_StartReversalQuiz(struct Self *self) {
    if (self->type != 0x23) {
    switch (data_ov002_022ce1a8.state) {
    case 0: {
        int sh = self->side << 4;
        Ov002_SendSlotsWithoutSourceId(&self->f0, (1 << (sh + self->idx)) ^ (0xffff << sh));
        data_ov002_022ce1a8.state++;
        return 0;
    }
    case 1:
        if (data_ov002_022cf08c.players[self->side & 1].handCount != 0) {
            func_ov002_021d7b50((void *)self->side, 0);
            return 0;
        }
        data_ov002_022ce1a8.state++;
        return 0;
    }
    }
    return 1;
}
