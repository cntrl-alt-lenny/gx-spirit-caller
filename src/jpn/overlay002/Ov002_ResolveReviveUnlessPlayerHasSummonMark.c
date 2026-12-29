#include "../game/ov002_player_fields.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_resolve_summon.h"

int Ov002_ResolveReviveUnlessPlayerHasSummonMark(Ov002Effect *self, Ov002Effect *previous) {
    unsigned int flags = gOv002_Duel.players[self->player & 1].slots[PLAYER_EFFECTS].flags;
    if ((flags >> 16) & 1) {
        return 0;
    }
    Ov002_ResolveReviveGraveTarget(self, previous);
    return 0;
}
