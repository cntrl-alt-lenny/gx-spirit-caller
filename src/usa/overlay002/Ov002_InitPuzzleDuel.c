#include "../game/ov002_field.h"

/* Setup also uses the word immediately after the two player types. */
typedef struct {
    int randomSeed, localPlayer, playerType[2], startingPlayer;
    char pad14[0x218];
} DuelSetup;
extern DuelSetup data_ov002_022cd65c;
#define SETUP data_ov002_022cd65c

enum { PUZZLE_DUEL = 3, COMPUTER_PLAYER = 1 };

extern void Ov002_ResetDuelState(void);
extern void Ov002_LoadPuzzleDuel(char *script);

int Ov002_InitPuzzleDuel(char *script) {
    Ov002_ResetDuelState();
    DUEL.duelKind = PUZZLE_DUEL;
    SETUP.randomSeed = 0;
    SETUP.localPlayer = 0;
    SETUP.playerType[SETUP.localPlayer] = 0;
    SETUP.playerType[SETUP.localPlayer ^ 1] = COMPUTER_PLAYER;
    SETUP.startingPlayer = SETUP.localPlayer;
    DUEL.turnCount = 9;
    DUEL.timeUpTurn = 0xffff;
    DUEL.randomSeed = SETUP.randomSeed;
    Ov002_LoadPuzzleDuel(script);
    return 1;
}
