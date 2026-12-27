/* Ov002_ResolvePikerusSecondSight: arg-bit-packing. The u8
 * type forces the redundant `and #0xff` on the provably-small value. */
typedef unsigned short u16;
struct S { u16 f0; u16 bit0:1; u16 rest:15; };
extern char data_ov002_022d008c[];
extern void Ov002_AddPlayerEffect(int player, int f0, int packed, int z);
int Ov002_ResolvePikerusSecondSight(struct S *self) {
    unsigned char t = (*(int *)(data_ov002_022d008c + 0xcec) == self->bit0) + 2;
    Ov002_AddPlayerEffect(1 - self->bit0, self->f0, (u16)((t << 4) | 1), 0);
    return 0;
}
