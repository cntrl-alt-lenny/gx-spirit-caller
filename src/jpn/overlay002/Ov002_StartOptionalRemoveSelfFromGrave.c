#include "../game/ov002_effect.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_start_effect.h"
#include "../game/ov002_summon_rules.h"

#include "../game/ov002_duel.h"

int Ov002_StartOptionalRemoveSelfFromGrave(Ov002Effect *self, Ov002Effect *previous) {
    int result;
    if (Ov002_CanRemoveSelfForSummon(self) == 0) {
        return -1;
    }
    result = Ov002_StartOptionalActivation(self, previous);
    if (result == 1) {
        int graveIndex = Ov002_FindInGrave(self->player, self->copy);
        Ov002CardWord *card = &gOv002_Duel.players[self->player & 1].grave[graveIndex];
        Ov002_QueueRemoveFromPlayByGraveCopy(self->player, card, 0);
    }
    return result;
}
