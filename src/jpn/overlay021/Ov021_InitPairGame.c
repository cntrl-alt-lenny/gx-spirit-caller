#include "../game/card_data.h"
#include "../game/card_tests.h"
#include "../game/card_tables.h"

/*
 * Card_GetId  the id of a card
 * Card_IsToken  is it a token?
 * Card_WasObtained  a flag of the card in the saved game
 */

#include "../game/ov021_core.h"

/* The three Egyptian gods */
enum { CARD_OBELISK = 4998, CARD_SLIFER = 4999, CARD_RA = 5000 };

/* Clears the game and lists the cards it may use: those with the flag, without tokens and
 * gods. The flag presumably means that the player has had the card. */
int Ov021_InitPairGame(PairGame *game) {
    int i, card;
    int limit;

    Fill32(0, &gOv021_PairGame, sizeof(PairGame));
    game->state = 0;
    game->timer = 0;
    game->column = 0;
    game->row = 0;
    game->score = 0;
    game->seed = (u16)gSharedState.frame;
    game->cardList = Memory_AllocForGroup(CARD_LIST_SIZE * sizeof(int), 4, 0);
    limit = gCardTableLength - 1;
    i = 0;
    game->cardListCount = 0;
    do {
        card = Card_GetId(i + 1);
        if (!Card_IsToken(card) && card != CARD_OBELISK && card != CARD_SLIFER
            && card != CARD_RA && Card_WasObtained(card)) {
            game->cardList[game->cardListCount++] = card;
            if (game->cardListCount >= CARD_LIST_SIZE) {
                break;
            }
        }
        i++;
    } while (i < limit);
    return 1;
}
