typedef unsigned short u16;
struct S { u16 f0; u16 bit0:1; u16 rest:15; };
extern char data_ov002_022cf0a0[];
extern int Ov002_CanRemoveFromGrave(int a, int b);
int Ov002_CanActivateFiendComedian(struct S *self) {
    unsigned int v = *(unsigned int *)(data_ov002_022cf0a0 + ((1 - self->bit0) & 1) * 0x868);
    if (v == 0) return 0;
    return Ov002_CanRemoveFromGrave(self->bit0, 1 - self->bit0) != 0;
}
