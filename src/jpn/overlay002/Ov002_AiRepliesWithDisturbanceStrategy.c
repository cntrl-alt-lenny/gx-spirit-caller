/* Ov002_AiRepliesWithDisturbanceStrategy: helper(bit0, 0x1817, -1) > 0.
 */

struct F0228849c_F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F0228849c_Self {
    unsigned short pad0;
    struct F0228849c_F2 f2;
};

extern int Ov002_CountActiveCardsOf(unsigned int bit, unsigned int code, int mask);

int Ov002_AiRepliesWithDisturbanceStrategy(struct F0228849c_Self *self) {
    return Ov002_CountActiveCardsOf(self->f2.bit0, 0x1817, ~0) > 0;
}
