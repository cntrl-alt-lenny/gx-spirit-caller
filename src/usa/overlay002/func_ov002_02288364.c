/* func_ov002_02288364: helper(self, 1-bit0); bool tail.
 *
 * Variant V4, size 0x28.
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

extern int func_ov002_022579d0(struct F02288474_Self *self, unsigned int v);

int func_ov002_02288364(struct F02288474_Self *self) {
    return func_ov002_022579d0(self, 1 - self->f2.bit0) >= 2;
}
