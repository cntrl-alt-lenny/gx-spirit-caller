#include "game/ov002_effect.h"

/* Ov002_CanActivateConscription: C-39f self-consumed — helper(bit0, table[1-bit0]) != 0. */
typedef unsigned short u16;
extern char gOv002_Duel_DeckCount[];
extern int Ov002_CanSpecialSummon(int player);
int Ov002_CanActivateConscription(Ov002Effect *self) {
    unsigned int v = *(unsigned int *)(gOv002_Duel_DeckCount + ((1 - self->player) & 1) * 0x868);
    if (v == 0) return 0;
    return Ov002_CanSpecialSummon(self->player) != 0;
}
