#include "../game/ov002_effect_steps.h"
#include "../game/card_text.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_request.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

/* The other player picks a card of the hand: a monster that may be summoned is summoned, any other
 * card is discarded. */
int Ov002_ResolveAHeroEmerges(Ov002Effect *effect) {
    int handIndex;
    int cardId;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (!Ov002_CountFreeMonsterZones(effect->player)) {
            return 0;
        }
        if (!Ov002_CanSpecialSummon(effect->player)) {
            return 0;
        }
        if (!DUEL.players[effect->player & 1].handCount) {
            return 0;
        }
        Ov002_RequestChooseOtherHandCard(1 - effect->player, effect->id, 0);
        return 0x7f;
    case 0x7f:
        handIndex = DUEL.replyValues[0];
        cardId = DUEL.players[effect->player & 1].hand[handIndex].id;
        if (Card_IsMonster(cardId) && Ov002_CanSpecialSummonCard(effect->player, cardId)) {
            Ov002_StartSpecialSummonAskPosition(effect->player, &DUEL.players[effect->player & 1].hand[handIndex],
                    1, 0);
        } else {
            Ov002_DiscardHandCard(effect->player, handIndex, 0);
        }
        return 0;
    }
    return 0;
}
