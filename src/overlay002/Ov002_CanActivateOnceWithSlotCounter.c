/* Ov002_CanActivateOnceWithSlotCounter: C-39f — if pre() and 2-D table[bit0][b1_5] != 0,
 * return 1; else 0. Inverted polarity (body inside the if) so pre()==0
 * branches to the shared return 0. */
typedef unsigned short u16;
struct Sba30 { u16 f0; u16 bit0:1; u16 b1_5:5; u16 rest:10; };
extern char gOv002_Duel_SlotCounter[];
struct Ov002Effect;
extern int Ov002_CanActivateOncePerTurn(struct Sba30 *effect, struct Ov002Effect *previous);
int Ov002_CanActivateOnceWithSlotCounter(struct Sba30 *self, struct Ov002Effect *arg1) {
    if (Ov002_CanActivateOncePerTurn(self, arg1) != 0) {
        return *(int *)(gOv002_Duel_SlotCounter + (self->bit0 & 1) * 0x868 + self->b1_5 * 0x14) != 0;
    }
    return 0;
}
