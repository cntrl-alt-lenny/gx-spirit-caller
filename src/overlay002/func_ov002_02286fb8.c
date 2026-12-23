typedef unsigned short u16;
struct Self { u16 f0; u16 b0 : 1; u16 rest : 15; };

extern int func_ov002_021bbf50(int x);
extern int func_ov002_0227d660(int x, int y);
extern int func_ov002_021c3c50(int x, int y);

int func_ov002_02286fb8(struct Self *self) {
    if (func_ov002_021bbf50(1 - self->b0) == 0) return 0;
    if (func_ov002_0227d660(self->b0, 0) < 0) return 0;
    return func_ov002_021c3c50(self->b0, 4) != 0;
}
