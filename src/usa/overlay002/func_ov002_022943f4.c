typedef unsigned short u16;
struct Self { u16 f0; u16 b0 : 1; u16 rest : 15; };

extern int func_ov002_022575f0(struct Self *self);
extern int func_ov002_0228c754(int b0, int p, void *fn);
extern int func_ov002_021bd514(int b0, int i);

int func_ov002_022943f4(struct Self *self) {
    int p = func_ov002_0228c754(self->b0, func_ov002_022575f0(self), (void *)func_ov002_021bd514);
    if (p >= 0) {
        if (func_ov002_021bd514(self->b0, p) != 0) return 1;
    }
    return 0;
}
