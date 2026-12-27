/* Require a free zone for the summon and a non-zero count for this player. Tag 0x23 skips the final
 * flag check. */

struct Func0220052cF2 {
    unsigned short bit0 : 1;
    unsigned short pad1 : 5;
    unsigned short field6 : 6;
    unsigned short rest : 4;
};

struct Func0220052cSelf {
    unsigned short pad0;
    struct Func0220052cF2 f2;
};

extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct Func0220052cSelf *effect, int);
extern char data_ov002_022cf17c[];
extern char data_ov002_022cf288[];

int Ov002_CanActivateDarkMagicCurtain(struct Func0220052cSelf *self, int arg1) {
    int off;
    if (Ov002_CanActivateSpecialSummonWithFreeZone(self, arg1) == 0)
        return 0;
    off = (self->f2.bit0 & 1) * 0x868;
    if (*(int *)(data_ov002_022cf17c + off) == 0)
        return 0;
    if (self->f2.field6 != 0x23
        && ((*(unsigned int *)(data_ov002_022cf288 + off) >> 16) & 1))
        return 0;
    return 1;
}
