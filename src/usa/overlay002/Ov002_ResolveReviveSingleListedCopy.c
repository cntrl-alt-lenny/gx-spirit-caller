#include "game/ov002_areas.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

int Ov002_ResolveReviveSingleListedCopy(Ov002Effect *self, Ov002Effect *previous) {
    if (Ov002_CanActivateSpecialSummonWithFreeZone(self, previous) == 0) {
        return 0;
    }

    if (self->choiceCount == 1) {
        int location = Ov002_FindCard(Ov002_GetTargetCopy(self, 0));
        int gravePlayer = location & 0xff;
        int area = ((u16)location >> 8) & 0xff;
        int graveIndex = (u16)((unsigned int)location >> 16);

        if (area == GRAVE &&
                Ov002_CanSpecialSummonFromGrave(self->player, gravePlayer, graveIndex) != 0) {
            Ov002CardWord *card = &gOv002_Duel.players[gravePlayer & 1].grave[graveIndex];
            Ov002_StartSpecialSummonAskPosition(self->player, card, 1, self->id << 16);
        }
    }
    return 0;
}
