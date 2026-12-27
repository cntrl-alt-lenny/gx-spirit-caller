/* Require a copy without this effect, a free summon zone and a successful graveyard search. */

struct Func02202680F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};

struct Func02202680F4 {
    unsigned short pad : 6;
    unsigned short field9 : 9;
    unsigned short rest : 1;
};

struct Func02202680Self {
    unsigned short f0;
    struct Func02202680F2 f2;
    struct Func02202680F4 f4;
};

extern int Ov002_CopyHasEffect(unsigned int copy, unsigned int effectId);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct Func02202680Self *effect, int arg1);
extern int Ov002_FindInGrave(unsigned int player, unsigned int copy);

int Ov002_CanActivateReviveUnmarkedSelf(struct Func02202680Self *self, int arg1) {
    if (Ov002_CopyHasEffect(self->f4.field9, self->f0) != 0)
        return 0;
    if (Ov002_CanActivateSpecialSummonWithFreeZone(self, arg1) == 0)
        return 0;
    return Ov002_FindInGrave(self->f2.bit0, self->f4.field9) >= 0;
}
