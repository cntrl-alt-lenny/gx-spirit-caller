#include "../game/ov002_chain.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

/* Puts a lasting effect on this copy of the card, then summons it from the graveyard if it may be
 * summoned. The effect is put on it either way. */
int Ov002_ResolveTwinHeadedBehemoth(Ov002Effect *effect, Ov002Effect *context) {
    int graveIndex;
    int player;

    if (Ov002_CanActivateReviveUnmarkedSelf(effect, context) == 0) {
        return 0;
    }
    Ov002_QueueAddCopyEffect(effect->copy, effect->id, 5, 0);
    graveIndex = Ov002_FindInGrave(effect->player, effect->copy);
    if (graveIndex >= 0) {
        player = effect->player;
        if (Ov002_CanSpecialSummonFromGrave(player, player, graveIndex) != 0) {
            player = effect->player;
            Ov002_StartSpecialSummonAskPosition(
                    player, &DUEL.players[player & 1].grave[graveIndex], 1, 1);
        }
    }
    return 0;
}
