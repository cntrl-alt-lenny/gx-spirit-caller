#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"
/* Ov002_CanActivateEndPhaseGraveRemoval: if self->event==5, gate on
 * Ov002_CanRemoveFromGrave(self->player, self->player)!=0 and on the player-cf0a0
 * count (indexed by self->player) being nonzero; returns 1 whenever kind!=5
 * or both gates pass, 0 if either gate fails. */
#include "ov002_core.h"
#include "../game/ov002_card_search.h"

int Ov002_CanActivateEndPhaseGraveRemoval(Ov002Effect *self) {
    if (self->event == 5) {
        if (Ov002_CanRemoveFromGrave(self->player, self->player) == 0) {
            return 0;
        }
        if ((int)gOv002_Duel.players[self->player & 1].graveCount == 0) {
            return 0;
        }
    }
    return 1;
}
