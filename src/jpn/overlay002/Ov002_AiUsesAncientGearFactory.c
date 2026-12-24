typedef unsigned short u16;
struct S { u16 f0; u16 bit0:1; u16 rest:15; };
extern char data_ov002_022cf1a8[];
extern int func_ov002_021c9d34(int bit0);
int Ov002_AiUsesAncientGearFactory(struct S *self) {
    unsigned int v = *(unsigned int *)(data_ov002_022cf1a8 + (self->bit0 & 1) * 0x868);
    if ((v >> 17) & 1) return 0;
    return func_ov002_021c9d34(self->bit0) != 0;
}
