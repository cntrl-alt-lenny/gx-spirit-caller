/* Ov002_CanActivateShiensSpy: helper(self, 1-bit0); bool tail.
 *
 * Variant V4, size 0x28. Bool-from-helper
 * recipe + arg variant.
 */

struct F0220b0f8_F2 {
    unsigned short bit0 : 1;
    unsigned short pad  : 5;
    unsigned short tag6 : 6;
    unsigned short rest : 4;
};

struct F0220b0f8_Self {
    unsigned short f0;
    struct F0220b0f8_F2 f2;
};

extern int Ov002_CountFreeMonsterZonesFor(struct F0220b0f8_Self *self, unsigned int v);

int Ov002_CanActivateShiensSpy(struct F0220b0f8_Self *self) {
    return Ov002_CountFreeMonsterZonesFor(self, 1 - self->f2.bit0) != 0;
}
