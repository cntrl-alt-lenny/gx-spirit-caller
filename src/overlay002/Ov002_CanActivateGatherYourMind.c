#include "game/ov002_effect.h"
#include "game/ov002_areas.h"

/* Ov002_CanActivateGatherYourMind: C-39f self-preserved — if table[bit0] != 0,
 * return helper(bit0, 0xb, f0) == 0; else 0. Inverted polarity so the
 * v==0 path branches to the shared `return 0` (orig `beq`). */
typedef unsigned short u16;
extern char gOv002_Duel_DeckCount[];
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
int Ov002_CanActivateGatherYourMind(Ov002Effect *self) {
    int v = *(int *)(gOv002_Duel_DeckCount + (self->player & 1) * 0x868);
    if (v != 0) {
        return Ov002_SlotHasEffect(self->player, PLAYER_EFFECTS, self->id) == 0;
    }
    return 0;
}
