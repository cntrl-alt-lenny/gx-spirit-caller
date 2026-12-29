#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_events.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"
#include "../game/ov002_resolve_summon.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

int Ov002_ResolveSummonMoreCopiesFromDeck(Ov002Effect *effect) {
    int result, player, deckIndex;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (!Ov002_CountFreeMonsterZones(effect->player)) {
            return 0;
        }
        if (!Ov002_CanSpecialSummon(effect->player)) {
            return 0;
        }
        result = Ov002_ListCards(effect->player, effect->id, 0);
        if (!result) {
            Ov002_ShowPrompt(effect->player, MSG_NO_DECK_TARGET);
            return 120;
        }
        Ov002_BeginEventGroup();
        DUEL.dialogResult = 1;
        return 126;
    case 127:
        if (!Ov002_CountFreeMonsterZones(effect->player) || !Ov002_ListCards(effect->player,
                effect->id, 0)) {
            return 125;
        }
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            DUEL.dialogResult = 1;
        } else {
            Ov002_AskYesNoAboutCard(MSG_ASK_SUMMON_NAMED, effect->copy);
        }
        return 126;
    case 126:
        if (!DUEL.dialogResult) {
            return 125;
        }
        player = effect->player;
        deckIndex = Ov002_FindInDeckByName(player, effect->id);
        Ov002_StartSpecialSummonAskPosition(player, &DUEL.players[player & 1].deck[deckIndex], 1,
                0);
        return 127;
    case 125:
        Ov002_QueueDeckShuffle(effect->player);
        Ov002_EndEventGroup();
        return 0;
    case 120:
        Ov002_RequestShowOtherDeck(1 - effect->player);
        return 100;
    case 100:
        Ov002_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
