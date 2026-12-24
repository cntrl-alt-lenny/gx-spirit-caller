typedef unsigned short u16;

struct S {
    u16 f0;
    u16 bit0 : 1;
    u16 rest : 15;
};

extern int data_ov002_022ce288[];
extern char data_ov002_022cf16c[];
extern int Ov002_GetTargetCopy(struct S *self, int a);
extern int Ov002_FindInGrave(unsigned int bit, int b);
extern int func_ov002_021d7d0c(struct S *self, int a, void *p);
extern void Ov002_AddPlayerEffect(unsigned int bit, u16 f0, int k, unsigned int v);

int Ov002_ResolveFairyOfTheSpring(struct S *self) {
    switch (data_ov002_022ce288[0x5a8 / 4]) {
    case 0x80: {
        int idx = Ov002_FindInGrave(self->bit0, Ov002_GetTargetCopy(self, 0));
        unsigned int b;
        if (idx < 0) {
            return 0;
        }
        b = self->bit0;
        func_ov002_021d7d0c(self, self->bit0, data_ov002_022cf16c + (b & 1) * 0x868 + 0x418 + idx * 4);
        return 0x7f;
    }
    case 0x7f: {
        unsigned int v = Ov002_GetTargetCopy(self, 0);
        Ov002_AddPlayerEffect(self->bit0, self->f0, 1, (u16)v);
        return 0;
    }
    }
    return 0;
}
