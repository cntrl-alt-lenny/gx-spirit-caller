typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short pad1 : 5;
    unsigned short kind : 6;
    unsigned short pad12 : 2;
    unsigned short bit14 : 1;
    unsigned short pad15 : 1;
} S021ff3bc;
extern int Ov002_CanRemoveFromGrave(int arg0, int arg1);
extern int Ov002_CountInGrave(int side, unsigned int id);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(S021ff3bc *effect, int unused1);
extern char data_ov002_022cf09c[];
int Ov002_CanActivateHEROFlash(S021ff3bc *self, int arg1) {
    if (self->kind != 0x23) {
        if (Ov002_CanRemoveFromGrave(self->bit0, self->bit0) == 0) return 0;
        if (Ov002_CountInGrave(self->bit0, 0x1a0f) == 0) return 0;
        if (Ov002_CountInGrave(self->bit0, 0x1a10) == 0) return 0;
        if (Ov002_CountInGrave(self->bit0, 0x1a11) == 0) return 0;
        if (Ov002_CountInGrave(self->bit0, 0x1a12) == 0) return 0;
    }
    if (*(int *)(data_ov002_022cf09c + (self->bit0 & 1) * 0x868) == 0) return 0;
    return Ov002_CanActivateSpecialSummonWithFreeZone(self, arg1);
}
