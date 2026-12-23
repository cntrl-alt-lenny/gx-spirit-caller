#include "../game/ov002_duel.h"

extern int func_ov002_021babc8(int self, int idx, int arg);
extern void func_ov002_021df53c(int self, int idx, int v);
extern int func_ov002_021de850(int self, int idx, int a, int b);

int func_ov002_02263868(int self) {
    unsigned i = data_ov002_022cf08c.scanIndex;
    while (i <= 4) {
        if (func_ov002_021babc8(self, i, 0xfbd) != 0) {
            Ov002Player *s = &data_ov002_022cf08c.players[self & 1];
            Ov002Slot *q = s->slots;
            q = &q[i];
            unsigned w = *(u32 *)&q->card;
            func_ov002_021df53c(self, i, ((w << 2) >> 24) * 2 + ((w << 18) >> 31));
            func_ov002_021de850(self, i, 0, 0);
            data_ov002_022cf08c.scanIndex++;
            return 0;
        }
        i = data_ov002_022cf08c.scanIndex + 1;
        data_ov002_022cf08c.scanIndex = i;
    }
    return 1;
}
