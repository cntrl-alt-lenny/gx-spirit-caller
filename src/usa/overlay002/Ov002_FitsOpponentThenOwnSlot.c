/* Ov002_FitsOpponentThenOwnSlot: guard via Ov002_EffectFitsSlot(self), then branch on
 * a 2-value bitfield (hi8 at self+6) comparing arg1 against self->bit0. */
struct S022420ec {
    short pad0;
    unsigned short bit0 : 1;
    unsigned short rest1 : 15;
    short pad4;
    unsigned short lo8 : 8;
    unsigned short hi8 : 8;
};
extern int Ov002_EffectFitsSlot(struct S022420ec *effect, int player, int slot);

int Ov002_FitsOpponentThenOwnSlot(struct S022420ec *self, int arg1, int arg2) {
    if (Ov002_EffectFitsSlot(self, arg1, arg2) == 0) return 0;
    switch (self->hi8) {
    case 0: return arg1 != self->bit0;
    case 1: return arg1 == self->bit0;
    }
    return 1;
}
