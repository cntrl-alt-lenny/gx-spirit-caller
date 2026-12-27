#include "../game/ov002_list.h"
#include "../game/ov002_prompt.h"

/* Setup also uses the word immediately after the two player types. */
typedef struct {
    int randomSeed, localPlayer, playerType[2], startingPlayer;
} DuelSetup;
#define SETUP (*(DuelSetup *)&DUEL_INFO)
enum { SCREEN_LIFE_POINTS = 13, SCREEN_REFRESH_PILE = 20 };
extern char data_ov002_022cd670[], data_ov002_022cd778[];

extern void Ov002_ResetDuelState(void);
extern void func_ov002_021ba754(int player, void *in);
extern void Ov002_ShuffleDeck(int side);

extern void Ov002_QueueStoredCommands(int allCommands);
extern void Ov002_QueueCommand(unsigned short command, unsigned short, unsigned short,
        unsigned short);

/* Shuffle the starting player's deck first. Stored commands can replace the opening draws. */
int Ov002_InitDuel(void) {
    Ov002_ResetDuelState();
    DUEL.players[0].lifePoints = 8000;
    DUEL.players[1].lifePoints = 8000;
    func_ov002_021ba754(0, data_ov002_022cd670);
    func_ov002_021ba754(1, data_ov002_022cd778);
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
