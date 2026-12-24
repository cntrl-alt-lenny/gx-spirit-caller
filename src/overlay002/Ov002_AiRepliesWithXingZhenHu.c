/* Ov002_AiRepliesWithXingZhenHu: helper(self, 1-bit0); bool tail.
 *
 * Variant V4, size 0x28. Bool-from-helper
 * recipe + arg variant.
 */

struct F02288474_F2 {
    unsigned short bit0 : 1;
    unsigned short pad  : 5;
    unsigned short tag6 : 6;
    unsigned short rest : 4;
};

struct F02288474_Self {
    unsigned short f0;
    struct F02288474_F2 f2;
};

extern int Ov002_CountFittingSlotsOf(struct F02288474_Self *self, unsigned int v);

int Ov002_AiRepliesWithXingZhenHu(struct F02288474_Self *self) {
    return Ov002_CountFittingSlotsOf(self, 1 - self->f2.bit0) >= 2;
}
