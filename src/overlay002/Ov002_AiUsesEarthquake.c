/* Ov002_AiUsesEarthquake: helper(bit0, 0x12d7) > 0.
 *
 *   bl helper(bit0, 0x12d7); cmp #0; movgt #1; movle #0; pop
 */

struct F022953ec_F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F022953ec_Self {
    unsigned short pad0;
    struct F022953ec_F2 f2;
};

extern int Ov002_CountSlotMatches(unsigned int bit, unsigned int code);

int Ov002_AiUsesEarthquake(struct F022953ec_Self *self) {
    return Ov002_CountSlotMatches(self->f2.bit0, 0x12d7) > 0;
}
