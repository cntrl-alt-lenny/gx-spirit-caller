typedef unsigned short u16;
struct Self { u16 f0; u16 b0 : 1; u16 rest : 15; };

extern int func_ov002_022575f0(struct Self *self);
extern int func_ov002_0228c754(int b0, int p, void *fn);
extern int Ov002_CountOtherFaceUpMonstersWithSameId(int b0, int i);

int Ov002_AiUsesChthonianAlliance(struct Self *self) {
    int p = func_ov002_0228c754(self->b0, func_ov002_022575f0(self), (void *)Ov002_CountOtherFaceUpMonstersWithSameId);
    if (p >= 0) {
        if (Ov002_CountOtherFaceUpMonstersWithSameId(self->b0, p) != 0) return 1;
    }
    return 0;
}
