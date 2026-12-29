#include "../game/ov002_battle.h"
#include "../game/ov002_effect_steps.h"
#include "../game/card_text.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_events.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

extern int Card_CanBeNormalSummoned(int arg);

/* Reveal one card per step. Stop at the first monster that can be Normal Summoned.
 * Send it away if there is no free zone or the player or card fails a pre-summon check. */
int Ov002_ResolveMonsterGate(Ov002Effect *effect) {
    int state = EFFECTS.resolveResult;

    switch (state) {
    case RESOLVE_BEGIN:
        if (DUEL.players[effect->player & 1].deckCount == 0) {
            return 0;
        }
        return Ov002_ListCards(effect->player, effect->id, 0) ? 0x7e : 0x64;
    case 0x7e:
        Ov002_BeginEventGroup();
        return 0x7d;
    case 0x7d: {
        Ov002Player *row;
        u32 owner;
        int player = effect->player;
        u32 id;
        int offset = PLAYER_OFFSET(player);

        /* DUEL.players[player & 1].deckCount would give two registers the wrong way round. */
        /* Index from deckCount to retain the separate load before the deck lookup. */
        if (*(u32 *)((char *)&DUEL.players[0].deckCount + offset) != 0) {
            row = &DUEL.players[player & 1];
            id = row->deck[0].id;
            owner = row->deck[0].player;
            Ov002_QueueSendCardId(player, id);
            if (Ov002_IsCardVisible(player, DECK, 0) == 0) {
                Ov002_QueueFlipDeckTopDisplay(player);
            }
            Ov002_QueueShowTargetAtDeckTop(player);
            if (Card_IsMonster(id) != 0 && Card_CanBeNormalSummoned(id) != 0) {
                if (Ov002_CountFreeMonsterZones(effect->player) != 0 &&
                        Ov002_CanSpecialSummon(effect->player) != 0 &&
                        Ov002_CanSpecialSummonCard(effect->player, id) != 0) {
                    Ov002_StartSpecialSummonAskPosition(owner, row->deck, 1, 0);
                } else {
                    Ov002_SendDeckTopToGrave(player, 1, 0);
                }
            } else {
                Ov002_SendDeckTopToGrave(player, 1, 0);
                return 0x7d;
            }
        }
        return 0x7c;
    }
    case 0x7c:
        Ov002_EndEventGroup();
        return 0;
    case 0x64:
        Ov002_ShowPrompt(effect->player, MSG_NO_DECK_TARGET);
        return 0x63;
    case 0x63:
        Ov002_RequestShowOtherDeck(1 - effect->player);
        return 0x62;
    case 0x62:
        Ov002_QueueDeckShuffle(effect->player);
        return 0;
    default:
        return 0;
    }
}
