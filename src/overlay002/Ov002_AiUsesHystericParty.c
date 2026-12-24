/* Ov002_AiUsesHystericParty: C-39b 3-arg helper + early-return + tail-call. */

struct F02296b80_F2 { unsigned short bit0 : 1; unsigned short rest : 15; };
struct F02296b80_Self { unsigned short f0; struct F02296b80_F2 f2; };

extern int Ov002_CountListableCards(unsigned int bit, unsigned short f0, int zero);
extern int func_ov002_02291248(struct F02296b80_Self *self, int arg1);

int Ov002_AiUsesHystericParty(struct F02296b80_Self *self, int arg1) {
    if (Ov002_CountListableCards(self->f2.bit0, self->f0, 0) < 2) return 0;
    return func_ov002_02291248(self, arg1);
}
