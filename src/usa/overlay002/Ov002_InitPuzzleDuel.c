#include "../game/ov002_turn.h"

extern void Ov002_ResetDuelState(void);
extern void Ov002_LoadPuzzleDuel(char *script, ...);

int Ov002_InitPuzzleDuel(char *script) {
    Ov002_ResetDuelState();
    DUEL.duelKind = PUZZLE_DUEL;
    DUEL_INFO.randomSeed = 0;
    DUEL_INFO.localPlayer = 0;
    DUEL_INFO.playerType[DUEL_INFO.localPlayer] = 0;
    DUEL_INFO.playerType[DUEL_INFO.localPlayer ^ 1] = COMPUTER_PLAYER;
    DUEL_INFO.startingPlayer = DUEL_INFO.localPlayer;
    DUEL.turnCount = 9;
    DUEL.timeUpTurn = 0xffff;
    DUEL.randomSeed = DUEL_INFO.randomSeed;
    Ov002_LoadPuzzleDuel(script);
    return 1;
}
