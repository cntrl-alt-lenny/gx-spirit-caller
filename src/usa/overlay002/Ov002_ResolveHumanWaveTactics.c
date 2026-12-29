#include "game/ov002_choice_ids.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_events.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"
#include "../game/ov002_summon.h"

/* Special Summons from the Deck, up to one monster for each player effect with this card's id.
 * targets[0] is the number chosen. A chosen card with no free zone is destroyed. */
int Ov002_ResolveHumanWaveTactics(Ov002Effect *effect, Ov002Effect *context) {
    int count;
    Ov002CardWord *card;

    count = Ov002_CountSlotEffects(effect->player, PLAYER_EFFECTS, effect->id);
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
            return 0;
        }
        if (Ov002_ListCards(effect->player, effect->id, 0) == 0) {
            Ov002_ShowPrompt(effect->player, MSG_NO_DECK_TARGET);
            return 100;
        } else {
            Ov002_ShowPrompt(effect->player, MSG_SUMMON_FROM_DECK);
            return 127;
        }
    case 127:
        count = count < 32 ? count : 32;
        Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE + count, effect->id, 0);
        return 126;
    case 126:
        EFFECTS.targetIndex = 0;
        count = DUEL.dialogResult;
        effect->targets[0] = count;
        Ov002_BeginEventGroup();
        return 125;
    case 125:
        if (EFFECTS.targetIndex < effect->targets[0]) {
            if (Ov002_CountFreeMonsterZones(effect->player) != 0) {
                card = Ov002_GetListCardByOrder(EFFECTS.targetIndex + 1);
                Ov002_StartSpecialSummonAskPosition(effect->player, card, 1, effect->id << 16);
            } else {
                card = Ov002_GetListCardByOrder(EFFECTS.targetIndex + 1);
                int deckIndex = Ov002_FindInDeck(effect->player,
                        Ov002_GetListCardByOrder(EFFECTS.targetIndex + 1)->index * 2 +
                                card->player);
                Ov002_DestroyDeckCard(effect->player, deckIndex, 0);
            }
            EFFECTS.targetIndex++;
            return 125;
        }
        Ov002_EndEventGroup();
        return effect->targets[0] < count ? 100 : 99;
    case 100:
        Ov002_RequestShowOtherDeck(1 - effect->player);
        return 99;
    case 99:
        Ov002_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
