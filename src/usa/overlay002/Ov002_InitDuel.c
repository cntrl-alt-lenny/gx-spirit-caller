#include "game/deck_cards.h"
#include "../game/ov002_list.h"
#include "../game/ov002_prompt.h"

/* Setup also uses the word immediately after the two player types. */
typedef struct {
    int randomSeed, localPlayer, playerType[2], startingPlayer;
} DuelSetup;
#define SETUP (*(DuelSetup *)&DUEL_INFO)
enum { SCREEN_LIFE_POINTS = 13, SCREEN_REFRESH_PILE = 20 };
extern DeckCards gOv002_DuelInfo_StartingDecks[], gOv002_DuelInfo_Player1StartingDeck[];

extern void Ov002_ResetDuelState(void);
extern void Ov002_InitPlayerDecks(int player, DeckCards *lists);
extern void Ov002_ShuffleDeck(int player);

extern void Ov002_QueueStoredCommands(int allCommands);
extern void Ov002_QueueCommand(unsigned short command, unsigned short a, unsigned short b,
        unsigned short c);

/* Shuffle the starting player's deck first. Stored commands can replace the opening draws. */
int Ov002_InitDuel(void) {
    Ov002_ResetDuelState();
    DUEL.players[0].lifePoints = 8000;
    DUEL.players[1].lifePoints = 8000;
    Ov002_InitPlayerDecks(0, gOv002_DuelInfo_StartingDecks);
    Ov002_InitPlayerDecks(1, gOv002_DuelInfo_Player1StartingDeck);
    DUEL.randomSeed = SETUP.randomSeed;
    Ov002_ShuffleDeck(SETUP.startingPlayer);
    Ov002_ShuffleDeck(1 - SETUP.startingPlayer);
    Ov002_StartScreenCommand(SCREEN_LIFE_POINTS, 0, DUEL.players[0].lifePoints, 0);
    Ov002_StartScreenCommand(SCREEN_LIFE_POINTS, 1, DUEL.players[1].lifePoints, 0);
    Ov002_StartScreenCommand(SCREEN_REFRESH_PILE, 0, DECK, 0);
    Ov002_StartScreenCommand(SCREEN_REFRESH_PILE, 1, DECK, 0);
    Ov002_StartScreenCommand(SCREEN_REFRESH_PILE, 0, EXTRA_DECK, 0);
    Ov002_StartScreenCommand(SCREEN_REFRESH_PILE, 1, EXTRA_DECK, 0);
    DUEL.turnPlayer = SETUP.startingPlayer;
    DUEL.timeUpTurn = 0xffff;
    if (SETUP.playerType[0] == 3) {
        Ov002_QueueStoredCommands(0);
    } else if (DUEL.linked == 0 || PLAYER_TYPE[SETUP.startingPlayer] != REMOTE_PLAYER) {
        Ov002_QueueCommand(DUEL_CMD_START_DUEL, 0, 0, 0);
        Ov002_QueueCommand(
                (DUEL.turnPlayer ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_DRAW_CARDS, 0, 5, 0);
        Ov002_QueueCommand(
                ((1 - DUEL.turnPlayer) ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_DRAW_CARDS, 0, 5, 0);
    }
    return 1;
}
