typedef unsigned short u16;
struct S02204f6c { u16 f0; u16 bit0:1; u16 rest:15; };
extern char data_ov002_022cf098[];
int Ov002_CanActivateTrapDustshoot(struct S02204f6c *self) {
    unsigned int v = *(unsigned int *)(data_ov002_022cf098 + ((1 - self->bit0) & 1) * 0x868);
    return v >= 4;
}
