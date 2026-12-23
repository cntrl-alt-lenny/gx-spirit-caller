/* func_ov002_021ff710: helper(bit0, -1); bool tail.
 *
 * Variant V1, size 0x28. Bool-from-helper
 * recipe + arg variant. See `docs/research/brief-228-c39-wave3-sub-shapes.md`.
 */

struct F021ff710_F2 {
    unsigned short bit0 : 1;
    unsigned short pad  : 5;
    unsigned short tag6 : 6;
    unsigned short rest : 4;
};

struct F021ff710_Self {
    unsigned short f0;
    struct F021ff710_F2 f2;
};

extern int func_ov002_021bcd80(unsigned int bit0, int mask);

int func_ov002_021ff710(struct F021ff710_Self *self) {
    return func_ov002_021bcd80(self->f2.bit0, ~0) != 0;
}
