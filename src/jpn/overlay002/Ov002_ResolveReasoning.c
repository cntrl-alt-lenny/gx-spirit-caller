#include "../game/ov002_battle.h"
#include "game/ov002_choice_ids.h"
#include "../game/ov002_effect_steps.h"

extern unsigned int Card_GetLevel(int id);
extern int Card_IsMonster(int id);
extern int Card_CanBeNormalSummoned(int id);
extern void Ov002_ShowOpponentSelection(int player, int selection);
extern int Ov002_CountMonstersInDeck(int player);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_IsCardVisible(int player, int area, int index);
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);
extern void Ov002_QueueShowTargetAtDeckTop(int player);
extern void Ov002_QueueSendCardId(int player, int cardId);
extern void Ov002_SendDeckTopToGrave(int player, int count, int opposing);
extern void Ov002_QueueFlipDeckTopDisplay(int player);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_RequestShowOtherDeck(int player);
extern void Ov002_RequestNumber(int player, int effectId, int amount);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);
extern void Ov002_FormatDialogNumber(char *destination, const char *format, int value);

/* The other player declares a level. Cards go from the top of the Deck to the Graveyard until a
 * monster that can be Normal Summoned turns up. It is summoned if its level was not declared and
 * it can be Special Summoned; otherwise it goes to the Graveyard too. */
int Ov002_ResolveReasoning(Ov002Effect *effect) {
    char message[0x100];

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN: {
        u32 player;
        player = effect->player;
        if (DUEL.players[player & 1].deckCount == 0) {
            return 0;
        }
        if (Ov002_CountMonstersInDeck(player) == 0) {
            return 100;
        }
        Ov002_RequestNumber(1 - effect->player, effect->id, 0);
        return 0x7f;
    }
    case 0x7f:
        EFFECTS.targetIndex = DUEL.replyValues[0];
        /* A format below 0x10000 is a dialog text number. */
        Ov002_FormatDialogNumber(message, (const char *)0x130, DUEL.replyValues[0]);
        Ov002_ShowOpponentSelection(effect->player, (int)message);
        return 0x7e;
    case 0x7e:
        Ov002_BeginEventGroup();
        return 0x7d;
    case 0x7d: {
        u32 player;
        Ov002Player *row;
        u32 id;
        u32 owner;
        u32 offset;
        player = effect->player;
        offset = PLAYER_OFFSET(player);
        if (DUEL.players[player & 1].deckCount != 0) {
            row = (Ov002Player *)((char *)&DUEL + offset);

            id = row->deck[0].id;
            owner = row->deck[0].player;
            Ov002_QueueSendCardId(player, id);
            if (Ov002_IsCardVisible(player, DECK, 0) == 0) {
                Ov002_QueueFlipDeckTopDisplay(player);
            }
            Ov002_QueueShowTargetAtDeckTop(player);
            if (Card_IsMonster(id) != 0 && Card_CanBeNormalSummoned(id) != 0) {
                if (EFFECTS.targetIndex == Card_GetLevel(id)) {
                    Ov002_SendDeckTopToGrave(player, 1, 0);
                } else {
                    if (Ov002_CountFreeMonsterZones(effect->player) != 0 &&
                            Ov002_CanSpecialSummon(effect->player) != 0 &&
                            Ov002_CanSpecialSummonCard(effect->player, id) != 0) {
                        Ov002_StartSpecialSummonAskPosition(owner, row->deck, 1, 0);
                    } else {
                        Ov002_SendDeckTopToGrave(player, 1, 0);
                    }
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
    case 100:
        Ov002_ShowPrompt(effect->player, MSG_NO_DECK_TARGET);
        return 99;
    case 99:
        Ov002_RequestShowOtherDeck(1 - effect->player);
        return 98;
    case 98:
        Ov002_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
