/* func_ov002_02291114: helper(self, 1-bit0); bool tail.
 *
 * Variant V4, size 0x28. Bool-from-helper
 * recipe + arg variant. See `docs/research/brief-228-c39-wave3-sub-shapes.md`.
 */

struct F02291114_F2 {
    unsigned short bit0 : 1;
    unsigned short pad  : 5;
    unsigned short tag6 : 6;
    unsigned short rest : 4;
};

struct F02291114_Self {
    unsigned short f0;
    struct F02291114_F2 f2;
};

extern int func_ov002_02257ab8(struct F02291114_Self *self, unsigned int v);

int func_ov002_02291114(struct F02291114_Self *self) {
    return func_ov002_02257ab8(self, 1 - self->f2.bit0) > 0;
}
