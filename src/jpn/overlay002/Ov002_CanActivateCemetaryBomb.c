typedef unsigned short u16;
struct S02209160 { u16 f0; u16 bit0:1; u16 rest:15; };
extern char data_ov002_022cf0a0[];
int Ov002_CanActivateCemetaryBomb(struct S02209160 *self) {
    int v = *(int *)(data_ov002_022cf0a0 + ((1 - self->bit0) & 1) * 0x868);
    return v != 0;
}
