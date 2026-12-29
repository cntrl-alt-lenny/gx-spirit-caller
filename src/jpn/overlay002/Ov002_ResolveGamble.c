#include "../game/ov002_effect_steps.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_request.h"

/* A right call fills the hand up to five cards. A wrong one puts a lasting effect on the player. */
int Ov002_ResolveGamble(Ov002Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            DUEL.dialogResult = Ov002_Random(2);
        } else {
            Ov002_AskForCoinChoice(0x38);
        }
        return 0x7f;
    case 0x7f:
        Ov002_RequestCoinToss(effect->player, effect->slot, 1, DUEL.dialogResult);
        return 0x7e;
    case 0x7e:
        if (DUEL.replyValues[1]) {
            u32 player = effect->player;
            u32 handCount = DUEL.players[player & 1].handCount;

            if (handCount < 5) {
                Ov002_QueueEffectDraw(player, 5 - handCount);
            }
        } else {
            Ov002_QueueAddPlayerEffect(effect->player, effect->id, 0x21, 0);
        }
        return 0xa;
    default:
        return 0;
    }
}
