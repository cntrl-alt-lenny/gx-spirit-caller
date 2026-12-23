#include "../game/ov021_core.h"

extern int data_020b4674;                       /* the number of cards, counted from 0 */
/* In spite of its name this allocates. */
extern void *Task_PostLocked(int size, int align, int flags);
extern u32 func_0202b08c(int index);            /* the id of a card */
extern int func_0202e2a4(int card);             /* is it a token? */
extern int func_0202bacc(int card);             /* a flag of the card in the saved game */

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
    game->seed = (u16)data_02103fcc.frame;
    game->cardList = Task_PostLocked(CARD_LIST_SIZE * sizeof(int), 4, 0);
    limit = data_020b4674 - 1;
    i = 0;
    game->cardListCount = 0;
    do {
        card = func_0202b08c(i + 1);
        if (!func_0202e2a4(card) && card != CARD_OBELISK && card != CARD_SLIFER
            && card != CARD_RA && func_0202bacc(card)) {
            game->cardList[game->cardListCount++] = card;
            if (game->cardListCount >= CARD_LIST_SIZE) {
                break;
            }
        }
        i++;
    } while (i < limit);
    return 1;
}
