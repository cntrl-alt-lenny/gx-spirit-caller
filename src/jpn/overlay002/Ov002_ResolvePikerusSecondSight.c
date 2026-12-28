#include "../game/ov002_effect.h"

/* Ov002_ResolvePikerusSecondSight: arg-bit-packing. The u8
 * type forces the redundant `and #0xff` on the provably-small value. */
typedef unsigned short u16;
extern char data_ov002_022d008c[];
extern void Ov002_AddPlayerEffect(int player, int f0, int packed, int z);
int Ov002_ResolvePikerusSecondSight(Ov002Effect *self) {
    unsigned char t = (*(int *)(data_ov002_022d008c + 0xcec) == self->player) + 2;
    Ov002_AddPlayerEffect(1 - self->player, self->id, (u16)((t << 4) | 1), 0);
    return 0;
}
