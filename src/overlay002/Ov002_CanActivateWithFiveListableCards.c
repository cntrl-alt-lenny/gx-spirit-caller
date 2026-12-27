/* Ov002_CanActivateWithFiveListableCards: helper(bit0, self->f0, 0); bool tail.
 *
 * Variant V5, size 0x2c. Bool-from-helper
 * recipe + arg variant.
 */

struct F02201a40_F2 {
    unsigned short bit0 : 1;
    unsigned short pad  : 5;
    unsigned short tag6 : 6;
    unsigned short rest : 4;
};

struct F02201a40_Self {
    unsigned short f0;
    struct F02201a40_F2 f2;
};

extern int Ov002_CountListableCards(unsigned int player, unsigned int card, unsigned int filter);

int Ov002_CanActivateWithFiveListableCards(struct F02201a40_Self *self, int unused1) {
    return Ov002_CountListableCards(self->f2.bit0, self->f0, 0) >= 5;
}
