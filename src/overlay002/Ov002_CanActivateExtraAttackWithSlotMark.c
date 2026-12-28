/* Ov002_CanActivateExtraAttackWithSlotMark: C-39b helper(bit0, multi5, f0) == 0 → return 0; tail. */

struct F0220d5f4_F2 {
    unsigned short bit0   : 1;
    unsigned short multi5 : 5;
    unsigned short rest   : 10;
};
struct F0220d5f4_Self { unsigned short f0; struct F0220d5f4_F2 f2; };

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
struct Ov002Effect;
extern int Ov002_CanActivateExtraAttack(struct F0220d5f4_Self *effect, struct Ov002Effect *context);

int Ov002_CanActivateExtraAttackWithSlotMark(struct F0220d5f4_Self *self, struct Ov002Effect *arg1) {
    if (Ov002_SlotHasEffect(self->f2.bit0, self->f2.multi5, self->f0) == 0) return 0;
    return Ov002_CanActivateExtraAttack(self, arg1);
}
