#include "../game/ov002_duel_info.h"
#include "../game/deck_cards.h"
#include "../game/ov002_list.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_command.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue.h"

enum { SCREEN_LIFE_POINTS = 13, SCREEN_REFRESH_PILE = 20 };

/* Shuffle the starting player's deck first. Stored commands can replace the opening draws. */
int Ov002_InitDuel(void) {
    Ov002_ResetDuelState();
    DUEL.players[0].lifePoints = 8000;
    DUEL.players[1].lifePoints = 8000;
    Ov002_InitPlayerDecks(0, gOv002_DuelInfo_StartingDecks);
    Ov002_InitPlayerDecks(1, gOv002_DuelInfo_Player1StartingDeck);
    DUEL.randomSeed = DUEL_INFO.randomSeed;
    Ov002_ShuffleDeck(DUEL_INFO.startingPlayer);
    Ov002_ShuffleDeck(1 - DUEL_INFO.startingPlayer);
    Ov002_StartScreenCommand(SCREEN_LIFE_POINTS, 0, DUEL.players[0].lifePoints, 0);
    Ov002_StartScreenCommand(SCREEN_LIFE_POINTS, 1, DUEL.players[1].lifePoints, 0);
    Ov002_StartScreenCommand(SCREEN_REFRESH_PILE, 0, DECK, 0);
    Ov002_StartScreenCommand(SCREEN_REFRESH_PILE, 1, DECK, 0);
    Ov002_StartScreenCommand(SCREEN_REFRESH_PILE, 0, EXTRA_DECK, 0);
    Ov002_StartScreenCommand(SCREEN_REFRESH_PILE, 1, EXTRA_DECK, 0);
    DUEL.turnPlayer = DUEL_INFO.startingPlayer;
    DUEL.timeUpTurn = 0xffff;
    if (DUEL_INFO.playerType[0] == 3) {
        Ov002_QueueStoredCommands(0);
    } else if (DUEL.linked == 0 || PLAYER_TYPE[DUEL_INFO.startingPlayer] != REMOTE_PLAYER) {
        Ov002_QueueCommand(DUEL_CMD_START_DUEL, 0, 0, 0);
        Ov002_QueueCommand(
                (DUEL.turnPlayer ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_DRAW_CARDS, 0, 5, 0);
        Ov002_QueueCommand(
                ((1 - DUEL.turnPlayer) ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_DRAW_CARDS, 0, 5, 0);
    }
    return 1;
}
