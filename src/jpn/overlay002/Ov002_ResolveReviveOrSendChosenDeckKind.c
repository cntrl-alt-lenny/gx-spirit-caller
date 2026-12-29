#include "../game/ov002_turn.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_ai.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"
#include "../game/ov002_resolve_summon.h"

int Ov002_ResolveReviveOrSendChosenDeckKind(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->event == EVENT_STANDBY) {
        return Ov002_ResolveReviveSelf(effect, previous);
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (!DUEL.players[(1 - effect->player) & 1].deckCount) {
            return 0;
        }
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            DUEL.dialogResult = Ov002_AiChooseDeckCardKind(1 - effect->player);
        } else {
            Ov002_AskFromFourOptions(0x104, 0x1b8, 0x1b9, 0x1ba, 0, 0xf);
        }
        return 0x7f;
    case 0x7f:
        EFFECTS.targetIndex = DUEL.dialogResult;
        Ov002_RequestShowSelection(1 - effect->player, effect->id, DUEL.dialogResult);
        return 0x7e;
    case 0x7e:
        Ov002_RequestCardListChoice(1 - effect->player, effect->id, EFFECTS.targetIndex);
        return 0x7d;
    case 0x7d:
        if (DUEL.replyValues[0]) {
            Ov002_QueueRemoveFromPlayOrSendToGrave(1 - effect->player, DUEL.replyValues[1], 1);
            return 0x7b;
        }
        Ov002_ShowPrompt(effect->player, MSG_NO_DECK_TARGET);
        return 0x7c;
    case 0x7c:
        Ov002_RequestShowOtherDeck(effect->player);
        return 0x7b;
    case 0x7b:
        Ov002_QueueDeckShuffle(1 - effect->player);
        return 0;
    }
    return 0;
}
