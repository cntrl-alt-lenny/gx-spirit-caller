typedef unsigned short u16;
struct Self { u16 f0; u16 b0 : 1; u16 rest : 15; };

extern int func_ov002_021bbf50(int x);
extern int func_ov002_0227da98(int x);

int func_ov002_022875c4(struct Self *self) {
    int n = func_ov002_021bbf50(1 - self->b0);
    n = n + func_ov002_021bbf50(self->b0);
    if (n <= 2) return 0;
    return func_ov002_0227da98(self->b0);
}
