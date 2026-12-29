#include "../game/ov002_chain.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_events.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

int Ov002_ResolveRopeOfLife(Ov002Effect *self, Ov002Effect *previous) {
    int graveIndex;
    int result;
    switch (EFFECTS.resolveResult) {
    case 0x80:
        result = Ov002_CanActivateSpecialSummonWithFreeZone(self, previous);
        if (result == 0) {
            return 0;
        }
        Ov002_BeginEventGroup();
        EFFECTS.targetIndex = 0;
        return 0x7f;
    case 0x7f:
        if (EFFECTS.targetIndex < self->choiceCount && Ov002_CountFreeMonsterZones(self->player) !=
                0) {
            graveIndex = Ov002_FindInGrave(self->player, self->targets[EFFECTS.targetIndex]);
            if (graveIndex >= 0 && Ov002_CanSpecialSummonFromGrave(self->player, self->player,
                    graveIndex) != 0) {
                Ov002_StartSpecialSummonAskPosition(self->player,
                        &gOv002_Duel.players[self->player & 1].grave[graveIndex], 1,
                        self->id << 16);
            }
            EFFECTS.targetIndex++;
            return 0x7f;
        }
        return 0x7e;
    case 0x7e:
        Ov002_EndEventGroup();
        return 0;
    default:
        return 0;
    }
}
