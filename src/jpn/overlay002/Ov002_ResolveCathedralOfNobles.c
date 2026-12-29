#include "../game/ov002_effect_steps.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

/* With no candidate, request a reveal (skipped for an empty Deck). Both paths shuffle. */
int Ov002_ResolveCathedralOfNobles(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
            return 0;
        }
        if (Ov002_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (Ov002_ListCards(effect->player, effect->id, 0) == 0) {
            Ov002_ShowPrompt(effect->player, MSG_NO_DECK_TARGET);
            return 0x6e;
        } else {
            Ov002_ShowPrompt(effect->player, MSG_SUMMON_MONSTERS);
            return 0x7f;
        }
    case 0x7f:
        Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE, effect->id, 0);
        return 0x7e;
    case 0x7e:
        Ov002_StartSpecialSummonAskPosition(effect->player, Ov002_GetChosenListCard(), 1, 0);
        return 0x64;
    case 0x6e:
        Ov002_QueueSetHandOpen(effect->player, 1);
        return 0x6d;
    case 0x6d:
        Ov002_RequestShowOtherDeck(1 - effect->player);
        return 0x6c;
    case 0x6c:
        Ov002_QueueSetHandOpen(effect->player, 0);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}

