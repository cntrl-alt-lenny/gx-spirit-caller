/* Ov002_CanActivateFairyBox: identical body shape to 022015cc -- kind==0x12,
 * +0x14 !=0, then global word != self bit0. */
typedef unsigned short u16;

struct Self { u16 f0; u16 b0 : 1; u16 : 5; u16 kind : 6; char _p[0x14 - 4]; int f14; };

extern int gOv002_Battle;

int Ov002_CanActivateFairyBox(struct Self *self) {
    if (self->kind != 0x12) return 0;
    if (self->f14 == 0) return 0;
    return gOv002_Battle != self->b0;
}
