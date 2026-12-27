/* Ov002_ResolveSebeksBlessing: C-39 — guard on bit 2 of +4; else
 * Ov002_QueueGainLifePoints(bit0@2, (u16)f14); return 0. */
typedef unsigned short u16;
struct S0221b23c {
    u16 f0; u16 bit0:1; u16 r2:15; u16 b4lo:2; u16 bit2:1; u16 b4hi:13;
    char _6[0x14 - 6];
    int f14;
};
extern void Ov002_QueueGainLifePoints(int side, u16 amount);
int Ov002_ResolveSebeksBlessing(struct S0221b23c *self) {
    if (self->bit2) return 0;
    Ov002_QueueGainLifePoints(self->bit0, self->f14);
    return 0;
}
