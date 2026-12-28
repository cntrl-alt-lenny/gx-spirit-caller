#include "game/ov002_areas.h"

/* Ov002_CanActivateGatherYourMind: C-39f self-preserved — if table[bit0] != 0,
 * return helper(bit0, 0xb, f0) == 0; else 0. Inverted polarity so the
 * v==0 path branches to the shared `return 0` (orig `beq`). */
typedef unsigned short u16;
struct S { u16 f0; u16 bit0:1; u16 rest:15; };
extern char gOv002_Duel_DeckCount[];
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
int Ov002_CanActivateGatherYourMind(struct S *self) {
    int v = *(int *)(gOv002_Duel_DeckCount + (self->bit0 & 1) * 0x868);
    if (v != 0) {
        return Ov002_SlotHasEffect(self->bit0, PLAYER_EFFECTS, self->f0) == 0;
    }
    return 0;
}
