#include "../game/ov002_effect_steps.h"
#include "../game/ov002_events.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_request.h"

/* Each player picks a card in the other's hand to discard, the turn player first. Then both draw
 * one card. targetIndex counts the picks. */
int Ov002_ResolveDraggedDownIntoTheGrave(Ov002Effect *effect) {
    int chooser = DUEL.turnPlayer ^ EFFECTS.targetIndex;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (DUEL.players[0].handCount == 0 || DUEL.players[1].handCount == 0) {
            return 0;
        }
        EFFECTS.targetIndex = 0;
        Ov002_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        Ov002_RequestChooseOtherHandCard(chooser, effect->id, 1);
        return 0x7e;
    case 0x7e:
        Ov002_DiscardHandCard((1 - chooser), DUEL.replyValues[0], (1 - chooser) != effect->player);
        return 0x7d;
    case 0x7d:
        if (++EFFECTS.targetIndex < 2) {
            return 0x7f;
        }
        Ov002_EndEventGroup();
        return 0x7c;
    case 0x7c:
        Ov002_BeginEventGroup();
        Ov002_QueueEffectDraw(effect->player, 1);
        Ov002_QueueEffectDraw(1 - effect->player, 1);
        Ov002_EndEventGroup();
        return 0;
    default:
        return 0;
    }
}
