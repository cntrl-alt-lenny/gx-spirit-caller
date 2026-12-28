/* Ov002_CanActivateOrdealOfATraveler: E5 chain helper1(self, bit0) eq early + tail. */

struct F02204ef0_F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F02204ef0_Self {
    unsigned short pad0;
    struct F02204ef0_F2 f2;
};

extern int Ov002_CountHandExceptSource(struct F02204ef0_Self *self, int bit);
struct Ov002Effect;
extern int Ov002_CanActivateOnOpposingAttack(struct F02204ef0_Self *effect, struct Ov002Effect *arg1);

int Ov002_CanActivateOrdealOfATraveler(struct F02204ef0_Self *self, struct Ov002Effect *arg1) {
    if (Ov002_CountHandExceptSource(self, self->f2.bit0) == 0) return 0;
    return Ov002_CanActivateOnOpposingAttack(self, arg1);
}
