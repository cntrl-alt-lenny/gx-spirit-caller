#include "game/card_ids.h"
#include "game/ov002_choice_ids.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_events.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"

int Ov002_ResolveOjamagic(Ov002Effect *effect) {
    int state = EFFECTS.resolveResult;
    int firstIndex, secondIndex, thirdIndex;

    switch (state) {
    case RESOLVE_BEGIN:
        firstIndex = Ov002_FindInDeckByName(effect->player, OJAMA_GREEN);
        secondIndex = Ov002_FindInDeckByName(effect->player, OJAMA_YELLOW);
        thirdIndex = Ov002_FindInDeckByName(effect->player, OJAMA_BLACK);

        if (firstIndex >= 0 && secondIndex >= 0 && thirdIndex >= 0) {
            Ov002_BeginEventGroup();
            if (firstIndex >= 0) {
                Ov002_AddDeckCardToHand(effect->player,
                        &DUEL.players[effect->player & 1].deck[firstIndex]);
            }
            if (secondIndex >= 0) {
                Ov002_AddDeckCardToHand(effect->player,
                        &DUEL.players[effect->player & 1].deck[secondIndex]);
            }
            if (thirdIndex >= 0) {
                Ov002_AddDeckCardToHand(effect->player,
                        &DUEL.players[effect->player & 1].deck[thirdIndex]);
            }
            Ov002_EndEventGroup();
            return 0x64;
        }
        Ov002_ShowPrompt(effect->player, MSG_NOTHING_TO_ADD);
        return 0x6f;
    case 0x6f:
        Ov002_RequestShowOtherDeck(1 - effect->player);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
