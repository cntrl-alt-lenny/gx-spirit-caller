#include "../game/ov002_battle.h"
#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern int Card_CanBeNormalSummoned(int arg); /* 0 for a Special-Summon-only monster and for card 0x17c4 */
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_IsCardVisible(int player, int area, int index); /* Is the card visible? */
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CanSpecialSummonCard(int player, int cardId); /* Can the player Special Summon this card? */
extern void Ov002_QueueShowTargetAtDeckTop(int player);
extern void Ov002_QueueSendCardId(int player, int cardId);
extern void Ov002_SendDeckTopToGrave(int a, int b, int c);
extern void Ov002_QueueFlipDeckTopDisplay(int player);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_BeginEventGroup(void); /* Opens a group of events. */
extern void Ov002_EndEventGroup(void); /* Closes it. */
extern void Ov002_RequestShowOtherDeck(int player); /* Offers a look at the other player's Deck. */
/* Special Summons a card. The player chooses the position. */
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);

/* Turns up the top card of the Deck, one per step, until it is a monster that passes
 * Card_CanBeNormalSummoned. That one is Special Summoned if it can be. Every other card is sent to the
 * Graveyard, or removed from play if a rule says so. If the Deck has only Special-Summon-only
 * monsters or none, the opponent may look through it and it is shuffled. */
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
