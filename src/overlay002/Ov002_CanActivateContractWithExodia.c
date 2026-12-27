typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short pad1 : 5;
    unsigned short kind : 6;
    unsigned short pad12 : 2;
    unsigned short bit14 : 1;
    unsigned short pad15 : 1;
} S021ff3bc;

extern int Ov002_CanActivateSpecialSummonWithFreeZone(S021ff3bc *effect, int unused1);
extern int Ov002_CountInGrave(int side, unsigned int id);
extern int Ov002_CountInHand(int arg0, int arg1);

int Ov002_CanActivateContractWithExodia(S021ff3bc *p, int unused1) {
    if (Ov002_CanActivateSpecialSummonWithFreeZone(p, unused1) == 0) return 0;
    if (p->kind != 0x23) {
        if (Ov002_CountInGrave(p->bit0, 0xfb7) == 0) return 0;
        if (Ov002_CountInGrave(p->bit0, 0xfb8) == 0) return 0;
        if (Ov002_CountInGrave(p->bit0, 0xfb9) == 0) return 0;
        if (Ov002_CountInGrave(p->bit0, 0xfba) == 0) return 0;
        if (Ov002_CountInGrave(p->bit0, 0xfbb) == 0) return 0;
    }
    if (Ov002_CountInHand(p->bit0, 0x1645) == 0) return 0;
    return 1;
}

