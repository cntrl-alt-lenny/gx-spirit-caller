/* Ov002_CanActivateDiscardSpellWithFreeZone: E5 chain helper1(bit0) eq early + tail. */

struct F0220a780_F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F0220a780_Self {
    unsigned short pad0;
    struct F0220a780_F2 f2;
};

extern int Ov002_CountFreeMonsterZones(int bit);
struct Ov002Effect;
extern int Ov002_CanActivateDiscardSpellOnce(struct F0220a780_Self *self, struct Ov002Effect *arg1);

int Ov002_CanActivateDiscardSpellWithFreeZone(struct F0220a780_Self *self, struct Ov002Effect *arg1) {
    if (Ov002_CountFreeMonsterZones(self->f2.bit0) == 0) return 0;
    return Ov002_CanActivateDiscardSpellOnce(self, arg1);
}
