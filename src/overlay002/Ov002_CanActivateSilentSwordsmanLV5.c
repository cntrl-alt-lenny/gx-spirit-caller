/* Check the current turn's 0x1814 mark before calling Ov002_CanActivateSendSelfToLevelUp. */

struct F022093c4_F2 {
    unsigned short bit0   : 1;
    unsigned short multi5 : 5;
    unsigned short rest   : 10;
};
struct F022093c4_Self { unsigned short f0; struct F022093c4_F2 f2; };

extern int Ov002_SlotHasCurrentTurnEffect(unsigned int player, unsigned int slot, int effectId);
extern int Ov002_CanActivateSendSelfToLevelUp(struct F022093c4_Self *self, int arg1);

int Ov002_CanActivateSilentSwordsmanLV5(struct F022093c4_Self *self, int arg1) {
    if (Ov002_SlotHasCurrentTurnEffect(self->f2.bit0, self->f2.multi5, 0x1814) == 0) return 0;
    return Ov002_CanActivateSendSelfToLevelUp(self, arg1);
}
