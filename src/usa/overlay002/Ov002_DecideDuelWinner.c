#include "../game/ov002_turn.h"

extern int Ov002_EvaluatePlayerWinResult(int player);

int Ov002_DecideDuelWinner(void) {
    int localResult, otherResult;

    if (DUEL.linked != 0) {
        if (PLAYER_TYPE[DUEL.turnPlayer] == REMOTE_PLAYER) {
            return 0;
        }
    }
    localResult = Ov002_EvaluatePlayerWinResult(DUEL_INFO.localPlayer);
    otherResult = Ov002_EvaluatePlayerWinResult(DUEL_INFO.localPlayer ^ 1);
    if (localResult != 0 || otherResult != 0 || DUEL.over != 0) {
        DUEL.players[DUEL_INFO.localPlayer & 1].result = localResult;
        DUEL.players[(DUEL_INFO.localPlayer ^ 1) & 1].result = otherResult;
        if (localResult != 0 && otherResult == 0) {
            DUEL.winner = WIN_LOCAL;
        } else if (localResult == 0 && otherResult != 0) {
            DUEL.winner = WIN_OTHER;
        } else {
            DUEL.winner = WIN_DRAW;
        }
        DUEL.over = 1;
        return 1;
    }
    return 0;
}
