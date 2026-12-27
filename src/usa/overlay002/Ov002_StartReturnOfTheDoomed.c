/* Ov002_StartReturnOfTheDoomed: tag6 != 0x23 → helper(bit0, 1, 1, 0); return 1. */

struct F021f650c_F2 {
    unsigned short bit0 : 1;
    unsigned short pad5 : 5;
    unsigned short tag6 : 6;
    unsigned short rest : 4;
};
struct F021f650c_Self {
    unsigned short pad0;
    struct F021f650c_F2 f2;
};

extern void Ov002_RequestDiscardAsCost(unsigned int player, unsigned int count,
        unsigned int monstersOnly, unsigned int spellsOnly);

int Ov002_StartReturnOfTheDoomed(struct F021f650c_Self *self) {
    if (self->f2.tag6 != 0x23) {
        Ov002_RequestDiscardAsCost(self->f2.bit0, 1, 1, 0);
    }
    return 1;
}
