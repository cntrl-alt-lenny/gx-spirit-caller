#include "ov002_core.h"

extern char data_ov002_022cf08c[];
extern int func_ov002_021c2d54(unsigned int bit, int code);
extern void func_ov002_021d7c1c(struct Ov002Self *self, unsigned int bit, void *p);

int func_ov002_022122a4(struct Ov002Self *self) {
    int idx = func_ov002_021c2d54(self->b0, 0x12E5);
    if (idx >= 0) {
        func_ov002_021d7c1c(self, self->b0, data_ov002_022cf08c + (self->b0 & 1) * 0x868 + 0x418 + idx * 4);
    }
    return 0;
}
