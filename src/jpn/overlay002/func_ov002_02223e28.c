#include "ov002_core.h"

extern char data_ov002_022ce1a8[];
extern char data_ov002_022d0d8c[];
extern void Ov002_QueueRemoveFromPlayOrSendToGrave(int a, int b, int c);
extern void func_ov002_0226af64(int a);
extern void func_ov002_0226b0a4(int a, int b, int c);

int func_ov002_02223e28(struct Ov002Self *self) {
    switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
    case 0x80:
        func_ov002_0226b0a4(1 - self->b0, self->f0, 0);
        return 0x7f;
    case 0x7f:
        if (*(u16 *)(data_ov002_022d0d8c + 0xb0) == 0) return 0x7e;
        Ov002_QueueRemoveFromPlayOrSendToGrave(1 - self->b0, *(u16 *)(data_ov002_022d0d8c + 0xb2), 1);
        return 0x7d;
    case 0x7e:
        func_ov002_0226af64(self->b0);
        return 0x7d;
    case 0x7d:
        Ov002_QueueDeckShuffle(1 - self->b0);
        return 0;
    }
    return 0;
}
