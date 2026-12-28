#include "../game/ov002_effect.h"

typedef unsigned short u16;
extern char gOv002_Duel_DeckCount[];
int Ov002_CanActivateCorpseOfYataGarasu(Ov002Effect *self) {
    int v = *(int *)(gOv002_Duel_DeckCount + (self->player & 1) * 0x868);
    return v != 0 ? 2 : 0;
}
