#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_summon_rules.h"

int Ov002_CanActivateFusionFromList(Ov002Effect *effect, Ov002Effect *previous) {
    u32 swapPlayer = effect->swapPlayer;
    u32 player = effect->player ^ swapPlayer;

    if (Ov002_CanSpecialSummon(player) == 0) {
        return 0;
    }
    if (Ov002_CountActiveCards(NON_FUSION_AREA) != 0) {
        return 0;
    }
    if ((int)player == DUEL_INFO.localPlayer) {
        /* Set the local reason code before testing the list, even if the test succeeds. */
        TURN.actionBlockReason = 14;
    }
    if (Ov002_CountListableCards(player, effect->id, 0) == 0) {
        return 0;
    }
    return 1;
}
