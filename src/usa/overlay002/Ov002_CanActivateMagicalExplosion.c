extern int Ov002_CountInGraveByType(int player, int code);
extern int data_ov002_022cf098[];

struct Self0 { unsigned short f0; unsigned short bit0 : 1; unsigned short _r : 15; };

int Ov002_CanActivateMagicalExplosion(struct Self0 *self) {
    if (Ov002_CountInGraveByType(self->bit0, 0x16) != 0) {
        int val = *(int *)((char *)data_ov002_022cf098 + (self->bit0 & 1) * 0x868);
        return val == 0;
    }
    return 0;
}
