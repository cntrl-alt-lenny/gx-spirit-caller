#include <nnsys/g2d.h>

typedef struct { unsigned int attr; unsigned short tile, pad; } Sprite;
typedef struct { int head[2]; int phase; int rest[6]; int value[2]; } State;
extern int Link_GetKind(void);
extern int Link_GetSignalStrength(void);
extern unsigned char data_ov002_022d0e9c[];
extern void func_ov002_022b3e78(State *, int);
extern void func_ov002_022b423c(State *, int);
extern void func_ov002_022b3b18(State *, int);
extern void func_ov002_022b4ce0(int *);
extern void func_ov002_022b4444(State *);
extern void func_ov002_022b4840(int *);
void func_ov002_022b4f94(State *self) {
    Sprite s;
    int i;
    if (self->head[0] == 0) return;
    for (i = 0; i < 2; i++) {
        func_ov002_022b3e78(self, i);
        func_ov002_022b423c(self, i);
    }
    if (Link_GetKind() != 0) {
        int tile = (0x4380 + (Link_GetSignalStrength() << 8)) / 32;
        s.attr = 0x40ef2001;
        s.tile = tile;
        NNS_G2dEntryOamManagerOam(data_ov002_022d0e9c, &s, 1);
    }
    if (self->phase == 0) return;
    func_ov002_022b4ce0((int *)self);
    func_ov002_022b4444(self);
    for (i = 0; i < 2; i++) func_ov002_022b3b18(self, i);
    func_ov002_022b4840((int *)self);
}


