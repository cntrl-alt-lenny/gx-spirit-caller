#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_turn.h"

extern int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern char gOv002_HandCounts[]; /* The first player's hand count. */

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
    if (i < *(u32 *)(gOv002_HandCounts + PLAYER_OFFSET(effect->player))) {
        do {
            if (Ov002_CountListableCards(effect->player, effect->id, i) != 0) {
                return 1;
            }
        } while (++i < DUEL.players[effect->player & 1].handCount);
    }
    return 0;
}
