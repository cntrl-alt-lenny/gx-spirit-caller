#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

enum { PICKED_UP_CARDS = 5 };
enum { ALL_MONSTER_ZONES = 0x1f001f };  /* bit slot + 16 * player */

/* Two shared work words have their own meaning while this effect resolves. */
#define PICKING_PLAYER EFFECTS.targetIndex
#define CARDS_LEFT EFFECTS.dieAttempt

/* So have the target words: for each player a mask of the zones filled here, and whether they may
 * Special Summon. */
#define SUMMONED_ZONES(player) effect->targets[player]
#define CAN_SUMMON(player) effect->targets[(player) + 2]

extern u32 Card_GetLevel(int id);
extern int Card_IsMonster(int id);
extern void Ov002_CopyCardWord(Ov002CardWord *dst, const Ov002CardWord *src);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_FindFreeMonsterZone(int player);
extern int Ov002_IsCardVisible(int player, int area, int index);    /* is the card there visible? */
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);     /* may the player Special Summon it? */
extern int Ov002_QueueMoveCopyDeckToHand(int player, Ov002CardWord *card, int show);
extern void Ov002_QueueShowTargetAtDeckTop(int player);
extern void Ov002_QueueShuffleMonsterSlots(unsigned int player, unsigned int mask);    /* shuffles face-down cards */
extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);
extern int Ov002_QueueDestroyCardInBattleBuffer(Ov002Effect *effect, int battleSide);
extern void Ov002_QueueSendCardId(int player, int cardId);
extern void Ov002_SendDeckTopToGrave(int player, int count, int opposing);
extern void Ov002_QueueFlipDeckTopDisplay(int player);
extern void Ov002_QueueHandShuffle(int player);
extern void Ov002_QueueWait(int threshold);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);

/* Requests destruction of all monsters. Then each player, the turn player first, picks up to five
 * cards. A monster up to Level 4 that can be summoned is placed on the field, face down or face
 * up. If there is no free zone or its owner may not Special Summon, it is sent to the Graveyard, or
 * removed from play if a rule says so. Every other card goes to the hand. */
int Ov002_ResolveCyberJar(Ov002Effect *effect) {
    Ov002Player *owner;
    int state;
    int player, side, id, i;

    if (effect->effectNegated) {
        return 0;
    }
    state = EFFECTS.resolveResult;
    switch (state) {
    case RESOLVE_BEGIN:
        Ov002_DestroySlots(effect, ALL_MONSTER_ZONES);
        if (effect->event == EVENT_AFTER_DAMAGE) {
            Ov002_QueueDestroyCardInBattleBuffer(effect, 0);
            Ov002_QueueDestroyCardInBattleBuffer(effect, 1);
        }
        return 0x7f;
    case 0x7f:
        PICKING_PLAYER = DUEL.turnPlayer;
        CARDS_LEFT = PICKED_UP_CARDS;
        SUMMONED_ZONES(0) = SUMMONED_ZONES(1) = 0;
        CAN_SUMMON(0) = Ov002_CanSpecialSummon(0);
        CAN_SUMMON(1) = Ov002_CanSpecialSummon(1);
        Ov002_QueueWait(30);
        Ov002_BeginEventGroup();
        return 0x7e;
    case 0x7e:
        player = PICKING_PLAYER;
        if (DUEL.players[player & 1].deckCount) {
            owner = &DUEL.players[player & 1];
            side = owner->deck[0].player;
            id = owner->deck[0].id;
            Ov002_QueueSendCardId(player, id);
            if (!Ov002_IsCardVisible(player, DECK, 0)) {
                Ov002_QueueFlipDeckTopDisplay(player);
            }
            Ov002_QueueShowTargetAtDeckTop(player);
            if (Card_IsMonster(id) && (int)Card_GetLevel(id) < 5 &&
                    Ov002_CanSpecialSummonCard(player, id)) {
                if (Ov002_CountFreeMonsterZones(side) > 0 && CAN_SUMMON(side) != 0) {
                    Ov002_CopyCardWord(LIST_CARDS, owner->deck);
                    return 0x7d;
                }
                Ov002_SendDeckTopToGrave(player, 1, 0);
                return 0x7a;
            }
            return 0x7c;
        }
        return 0x7a;
    case 0x7d:
        side = LIST_CARDS[0].player;
        Ov002_StartSpecialSummonAskPosition(side, LIST_CARDS, 0, 0);
        SUMMONED_ZONES(side) |= 1 << Ov002_FindFreeMonsterZone(side);
        return 0x7a;
    case 0x7c:
        player = PICKING_PLAYER;
        Ov002_QueueMoveCopyDeckToHand(player, DUEL.players[player & 1].deck, 0);
        return 0x7a;
    case 0x7a:
        if (--CARDS_LEFT > 0) {
            return 0x7e;
        }
        PICKING_PLAYER = 1 - PICKING_PLAYER;
        CARDS_LEFT = PICKED_UP_CARDS;
        return PICKING_PLAYER != DUEL.turnPlayer ? 0x7e : 0x78;
    case 0x78:
        for (i = 0; i < 2; i++) {
            player = DUEL.turnPlayer ^ i;
            Ov002_QueueShuffleMonsterSlots(player, SUMMONED_ZONES(player));
        }
        for (i = 0; i < 2; i++) {
            Ov002_QueueHandShuffle(DUEL.turnPlayer ^ i);
        }
        Ov002_EndEventGroup();
        return 0;
    default:
        return 0;
    }
}
