/* Ov002_CanActivateListSummonOnceWithHand: C-39f — two pre() guards, then table[bit0] != 0. */
typedef unsigned short u16;
struct S { u16 f0; u16 bit0:1; u16 rest:15; };
extern char gOv002_HandCounts[];
struct Ov002Effect;
extern int Ov002_CanActivateSpecialSummonFromList(struct S *effect, struct Ov002Effect *arg);
extern int Ov002_CanActivateOncePerTurn(struct S *effect, struct Ov002Effect *arg);
int Ov002_CanActivateListSummonOnceWithHand(struct S *self, struct Ov002Effect *arg) {
    if (Ov002_CanActivateSpecialSummonFromList(self, arg) == 0) return 0;
    if (Ov002_CanActivateOncePerTurn(self, arg) == 0) return 0;
    return *(int *)(gOv002_HandCounts + (self->bit0 & 1) * 0x868) != 0;
}
