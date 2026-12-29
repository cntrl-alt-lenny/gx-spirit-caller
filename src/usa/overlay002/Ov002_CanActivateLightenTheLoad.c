#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_field_counts.h"

/* Once per turn, with a listable card in the hand. Protector of the Sanctuary stops it outside
 * the draw phase. */
int Ov002_CanActivateLightenTheLoad(Ov002Effect *effect, Ov002Effect *context) {
    u32 i;

    if (Ov002_CanActivateOncePerTurn(effect, context) == 0) {
        return 0;
    }
    if (TURN.phase != DRAW_PHASE &&
            Ov002_CountActiveCardsOf(1 - effect->player, PROTECTOR_OF_THE_SANCTUARY, -1) != 0) {
        return 0;
    }
    i = 0;
    if (i < gOv002_Duel.players[effect->player & 1].handCount) {
        do {
            if (Ov002_CountListableCards(effect->player, effect->id, i) != 0) {
                return 1;
            }
        } while (++i < DUEL.players[effect->player & 1].handCount);
    }
    return 0;
}
