typedef unsigned short u16;

struct Self {
    u16 f_0;
    u16 bit0 : 1;
    u16 : 5;
    u16 kind : 6;
    u16 : 4;
};

extern int Ov002_CountMonstersByFaceAndPosition(int x, int a, int b);
extern int Ov002_CountMonsters(int x);

int Ov002_AiRepliesWithAFeintPlan(struct Self *self) {
    int r;
    if (self->kind != 3)
        return 0;
    r = Ov002_CountMonstersByFaceAndPosition(self->bit0, 0, 1);
    if (r == 0)
        return 0;
    if (r != Ov002_CountMonsters(self->bit0))
        return 0;
    return Ov002_CountMonstersByFaceAndPosition(1 - self->bit0, 1, 0) > 0;
}
