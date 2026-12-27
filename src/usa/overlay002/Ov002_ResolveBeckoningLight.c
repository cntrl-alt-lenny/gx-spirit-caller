#include "../game/ov002_duel.h"

struct RecF2 {
    u16 bit0 : 1;
    u16 _rest : 15;
};

struct Self0222ccb8 {
    u16 f0;
    struct RecF2 f2;
};

struct Ce288 {
    char _pad0[0x5a8];
    int f5a8;
    int f5ac;
};

extern struct Ce288 data_ov002_022ce1a8;

extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern int Ov002_GetListCardByOrder(int order);
extern void Ov002_DiscardHandCard(int arg0, int arg1, int arg2);
extern int func_ov002_021d7c1c(void *self, int player, int card);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_CountListableCards(int player, u16 card, int filter);

int Ov002_ResolveBeckoningLight(struct Self0222ccb8 *self) {
    switch (data_ov002_022ce1a8.f5a8 - 0x7d) {
    case 3: {
        /* state == 0x80 */
        int val = data_ov002_022cf08c.players[self->f2.bit0 & 1].handCount;
        data_ov002_022ce1a8.f5ac = val;
        return val != 0 ? 0x7f : 0;
    }
    case 2: {
        /* state == 0x7f */
        int val = data_ov002_022cf08c.players[self->f2.bit0 & 1].handCount;
        if (val == 0) {
            return 0x7e;
        }
        Ov002_DiscardHandCard(self->f2.bit0, 0, 0);
        return 0x7f;
    }
    case 1: {
        /* state == 0x7e */
        int local = data_ov002_022ce1a8.f5ac;
        int result = Ov002_CountListableCards(self->f2.bit0, self->f0, 0);
        int clamped;
        if (result < local) {
            return 0;
        }
        clamped = local;
        if (clamped >= 0x20) {
            clamped = 0x20;
        }
        Ov002_OpenCardList(self->f2.bit0, clamped + 6, self->f0, 0);
        data_ov002_022ce1a8.f5ac = 0;
        func_ov002_021e2a4c();
        return 0x7d;
    }
    case 0: {
        /* state == 0x7d */
        unsigned int local = data_ov002_022ce1a8.f5ac;
        unsigned int other = data_ov002_022cf08c.dialogResult;
        if (local < other) {
            int r = Ov002_GetListCardByOrder(local + 1);
            func_ov002_021d7c1c(self, self->f2.bit0, r);
            data_ov002_022ce1a8.f5ac++;
            return 0x7d;
        }
        func_ov002_021e2b6c();
        return 0;
    }
    default:
        return 0;
    }
}
