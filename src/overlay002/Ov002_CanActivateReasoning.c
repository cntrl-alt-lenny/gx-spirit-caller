#include "game/ov002_effect.h"

/* Ov002_CanActivateReasoning: C-39f bit0-indexed 0x868-table -> v != 0. */
typedef unsigned short u16;
extern char gOv002_Duel_DeckCount[];
int Ov002_CanActivateReasoning(Ov002Effect *self) {
    int v = *(int *)(gOv002_Duel_DeckCount + (self->player & 1) * 0x868);
    return v != 0;
}
