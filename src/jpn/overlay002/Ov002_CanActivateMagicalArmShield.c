typedef unsigned short u16;
extern char gOv002_Battle[];

struct Self02005ac {
    u16 f_0;
    u16 bit0 : 1;
    u16 : 5;
    u16 kind : 6;
    u16 : 4;
    char _pad[0x14 - 4];
    int f_14;
};

extern int Ov002_CountMonsters(int player);
extern int Ov002_CountFreeMonsterZonesFor(const void *unusedEffect, int player);

int Ov002_CanActivateMagicalArmShield(struct Self02005ac *self) {
    if (self->kind != 0x12)
        return 0;
    if (self->f_14 == 0)
        return 0;
    if (*(int *)gOv002_Battle == self->bit0)
        return 0;
    if (Ov002_CountMonsters(self->bit0) == 0)
        return 0;
    return Ov002_CountFreeMonsterZonesFor(self, self->bit0) != 0;
}
