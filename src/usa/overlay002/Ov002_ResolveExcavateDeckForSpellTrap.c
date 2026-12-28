#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern char gOv002_Duel_DeckCount[];
#define DECK_COUNT(p) (*(int *)(gOv002_Duel_DeckCount + PLAYER_OFFSET(p)))

extern int Card_IsMonster(int id);
extern int Ov002_CountMonstersInDeck(int player);
extern int Ov002_IsCardVisible(int player, int area, int index);
extern int Ov002_AddDeckCardToHand(int player, void *card);
extern void Ov002_QueueShowTargetAtDeckTop(int player);
extern void Ov002_QueueSendCardId(int player, int cardId);
extern void Ov002_SendDeckTopToGrave(int player, int count, int opposing);
extern void Ov002_QueueFlipDeckTopDisplay(int player);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_RequestShowOtherDeck(int player);

/* Shows the top cards of the deck. Monsters go to the grave; the first other card goes to the hand
 * and ends it. A deck of monsters only is shown to the other player and shuffled. */
int Ov002_ResolveExcavateDeckForSpellTrap(Ov002Effect *effect) {
    int player;
    Ov002Player *state;
    int id;
    int step = EFFECTS.resolveResult;

    switch (step) {
    case RESOLVE_BEGIN:
        if (DECK_COUNT(effect->player) == 0) {
            return 0;
        }
        if (DECK_COUNT(effect->player) == Ov002_CountMonstersInDeck(effect->player)) {
            return 0x64;
        }
        return 0x7e;
    case 0x7e:
        Ov002_BeginEventGroup();
        return 0x7d;
    case 0x7d:
        player = effect->player;
        if (DECK_COUNT(player) != 0) {
            state = &DUEL.players[player & 1];
            id = state->deck[0].id;
            Ov002_QueueSendCardId(player, id);
            if (Ov002_IsCardVisible(player, DECK, 0) == 0) {
                Ov002_QueueFlipDeckTopDisplay(player);
            }
            Ov002_QueueShowTargetAtDeckTop(player);
            if (Card_IsMonster(id) == 0) {
                Ov002_AddDeckCardToHand(player, state->deck);
                return 0x7c;
            }
            Ov002_SendDeckTopToGrave(player, 1, 0);
            return 0x7d;
        }
        return 0x7c;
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
    }
    return 0;
}
