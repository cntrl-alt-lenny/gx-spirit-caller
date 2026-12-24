typedef unsigned short u16;
struct Self { u16 f0; u16 b0 : 1; u16 rest : 15; };

extern int Ov002_CountMonsters(int x);
extern int func_ov002_0227d570(int x, int y);
extern int Ov002_CountInHandAtOrAboveLevel(int x, int y);

int Ov002_AiRepliesWithMagicalDimension(struct Self *self) {
    if (Ov002_CountMonsters(1 - self->b0) == 0) return 0;
    if (func_ov002_0227d570(self->b0, 0) < 0) return 0;
    return Ov002_CountInHandAtOrAboveLevel(self->b0, 4) != 0;
}
