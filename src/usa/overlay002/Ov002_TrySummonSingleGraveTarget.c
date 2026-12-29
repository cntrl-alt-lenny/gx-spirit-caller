#include "../game/ov002_chain.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

/* Summons the target if there is exactly one and it is still in a graveyard. Returns 1 then. */
int Ov002_TrySummonSingleGraveTarget(Ov002Effect *effect) {
    int player = effect->player ^ effect->swapPlayer;

    if (Ov002_CountFreeMonsterZones(player) == 0) {
        return 0;
    }
    if (Ov002_CanSpecialSummonExceptSource(effect->player, effect->id) == 0) {
        return 0;
    }
    if (effect->choiceCount == 1) {
        int location;
        u32 area;
        u32 gravePlayer;
        u32 graveIndex;

        location = Ov002_FindCard(Ov002_GetTargetCopy(effect, 0));
        area = ((u16)location >> 8) & 0xff;
        gravePlayer = location & 0xff;
        graveIndex = (u16)((u32)location >> 16);

        if (area == GRAVE &&
                Ov002_CanSpecialSummonFromGrave(player, gravePlayer, graveIndex) != 0) {
            Ov002_StartSpecialSummonAskPosition(player, &DUEL.players[gravePlayer &
                    1].grave[graveIndex], 1,
                    (int)effect->id << 16);
            return 1;
        }
    }
    return 0;
}
