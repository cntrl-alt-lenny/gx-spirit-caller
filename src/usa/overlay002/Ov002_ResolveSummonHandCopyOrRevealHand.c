#include "../game/ov002_battle.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_request.h"
#include "../game/ov002_summon.h"

/* Summons the copy named in bits 0 to 8 of effect->value from the hand. If it is not there, the
 * hand is shown to the opponent. Neither happens if the opponent has no cards in hand. */
int Ov002_ResolveSummonHandCopyOrRevealHand(Ov002Effect *effect) {
    int index;
    int state;

    index = Ov002_FindInHand(effect->player, effect->eventCopy);
    state = EFFECTS.resolveResult;

    switch (state) {
    case RESOLVE_BEGIN:
        if ((int)gOv002_Duel.players[(1 - effect->player) & 1].handCount == 0) {
            return 0;
        }
        if (index < 0) {
            Ov002_QueueSetHandOpen(effect->player, 1);
            return 0x6e;
        } else {
            Ov002_StartSpecialSummonAskPosition(
                    effect->player, DUEL.players[effect->player & 1].hand + index, 1, 0);
            return 0;
        }
    case 0x6e:
        Ov002_RequestCardPrompt(1 - effect->player, effect->id);
        return 0x64;
    case 0x64:
        Ov002_QueueSetHandOpen(effect->player, 0);
        return 0;
    }
    return 0;
}
