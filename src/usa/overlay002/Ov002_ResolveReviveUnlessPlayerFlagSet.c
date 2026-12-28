#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

extern char gOv002_Duel_PlayerFlags[];
extern int Ov002_ResolveReviveGraveTarget(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_ResolveReviveUnlessPlayerFlagSet(Ov002Effect *self, Ov002Effect *previous) {
    unsigned int flags = *(unsigned int *)(gOv002_Duel_PlayerFlags + (self->player &
            1) * sizeof(Ov002Player));
    if ((flags >> 16) & 1) {
        return 0;
    }
    Ov002_ResolveReviveGraveTarget(self, previous);
    return 0;
}
