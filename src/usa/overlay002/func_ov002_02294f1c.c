typedef unsigned short u16;
struct Self { u16 f0; u16 bit0 : 1; u16 rest : 15; };
struct Side { int value; char pad[0x864]; };
extern struct Side data_ov002_022cf08c[];
extern int func_ov002_022575f0(int arg0);
extern int func_ov002_0228c754(int arg0, unsigned int mask, int (*callback)(int, int));
extern int func_ov002_021c83ac(int a, int b);
extern int func_ov002_0228da7c(int player, int idx);
int func_ov002_02294f1c(struct Self *self) {
    int mask = func_ov002_022575f0((int)self);
    int index = func_ov002_0228c754(self->bit0, mask, func_ov002_0228da7c);
    if (index >= 0) {
        int value = func_ov002_021c83ac(self->bit0, index);
        if (data_ov002_022cf08c[(1 - self->bit0) & 1].value <= value / 2) return 1;
    }
    return 0;
}

