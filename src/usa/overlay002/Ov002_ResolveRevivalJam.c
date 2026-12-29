#include "../game/ov002_summon.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_summon_rules.h"

int Ov002_ResolveRevivalJam(Ov002Effect *self, Ov002Effect *previous) {
    int graveIndex;
    if (self->event != EVENT_STANDBY) {
        unsigned char countdown = (DUEL.turnPlayer == self->player) + 1;
        Ov002_QueueAddPlayerEffect(self->player, self->id, (u16)((countdown << 4) | 1), self->copy);
        return 0;
    }
    if (Ov002_CanActivateSpecialSummonWithFreeZone(self, previous) == 0) {
        return 0;
    }
    graveIndex = Ov002_FindInGrave(self->player, self->copy);
    if (graveIndex >= 0) {
        if (Ov002_CanSpecialSummonFromGrave(self->player, self->player, graveIndex) != 0) {
            Ov002_StartSpecialSummon(self->player, &gOv002_Duel.players[self->player &
                    1].grave[graveIndex], 1, SUMMON_DEFENCE, self->id << 16);
        }
    }
    return 0;
}
