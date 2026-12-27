/* Ov002_CanActivateAxeOfDespair: helper(bit0, -1); bool tail.
 *
 * Variant V1, size 0x28. Bool-from-helper
 * recipe + arg variant.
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

extern int Ov002_CountTributableMonstersExcept(unsigned int self, int excludeKey);

int Ov002_CanActivateAxeOfDespair(struct F021ff710_Self *self) {
    return Ov002_CountTributableMonstersExcept(self->f2.bit0, ~0) != 0;
}
