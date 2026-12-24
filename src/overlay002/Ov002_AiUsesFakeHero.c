/* Does the player have card 0x19fd and at least one card that func_0202f430 accepts? */

struct F02296b28_F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F02296b28_Self {
    unsigned short pad0;
    struct F02296b28_F2 f2;
};
extern int Ov002_CountInHand(unsigned int bit, unsigned int code);
extern int Ov002_CountFaceUpMonstersWhere(int player, int (*fn)(int));
extern int func_0202f430(int card);

int Ov002_AiUsesFakeHero(struct F02296b28_Self *self) {
    if (Ov002_CountInHand(self->f2.bit0, 0x19fd)) {
        return Ov002_CountFaceUpMonstersWhere(self->f2.bit0, func_0202f430) > 0;
    }
    return 0;
}
