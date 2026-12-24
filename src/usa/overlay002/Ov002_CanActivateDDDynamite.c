typedef unsigned short u16;
struct S0220a1dc { u16 f0; u16 bit0:1; u16 rest:15; };
extern char data_ov002_022cf0a8[];
int Ov002_CanActivateDDDynamite(struct S0220a1dc *self) {
    int v = *(int *)(data_ov002_022cf0a8 + ((1 - self->bit0) & 1) * 0x868);
    return v != 0;
}
