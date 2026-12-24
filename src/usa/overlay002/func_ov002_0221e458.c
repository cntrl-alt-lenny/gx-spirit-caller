typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short pad1 : 13;
    unsigned short bit14 : 1;
    unsigned short pad15 : 1;
} S021ff400;
extern struct { char pad[0x5a8]; int state; } data_ov002_022ce1a8;
extern int func_ov002_0225761c(void *self);
extern int func_ov002_021de318(int a, int b);
extern int func_ov002_021ff310(S021ff400 *p, int unused1);
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_021af8f0(int a, int b, int c, int d);
extern int *func_ov002_021afa94(void);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);
extern void func_ov002_021e267c(int self, int a, int b, int c);
int func_ov002_0221e458(S021ff400 *self, int arg1) {
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (func_ov002_021de318((int)self, func_ov002_0225761c(self))) return 0x7f;
        return 0x64;
    case 0x7f:
        if (!func_ov002_021ff310(self, arg1)) return 0x64;
        func_ov002_021ae320(self->bit0, 0x5e);
        return 0x7e;
    case 0x7e:
        func_ov002_021af8f0(self->bit0, 6, self->w0, 0);
        return 0x7d;
    case 0x7d:
        func_ov002_0227acc8(self->bit0, func_ov002_021afa94(), 1, 0);
        return 0x64;
    case 0x64:
        func_ov002_021e267c(self->bit0, self->w0, 1, 0);
        return 0;
    }
    return 0;
}
