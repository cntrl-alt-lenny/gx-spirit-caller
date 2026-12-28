#include "game/ov002_effect.h"

/* Ov002_CanActivateDestructionOfDestiny: C-39f bit0-indexed 0x868-table -> v >= 3. */
typedef unsigned short u16;
extern char gOv002_Duel_DeckCount[];
int Ov002_CanActivateDestructionOfDestiny(Ov002Effect *self) {
    unsigned int v = *(unsigned int *)(gOv002_Duel_DeckCount + (self->player & 1) * 0x868);
    return v >= 3;
}
