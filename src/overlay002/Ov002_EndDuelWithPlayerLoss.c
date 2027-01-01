#include "game/ov002_turn.h"
#include "game/ov002_queue.h"
#include "game/ov002_result.h"

void Ov002_EndDuelWithPlayerLoss(int loser) {
    int winner;
    int localPlayer;
    u16 unused;

    if (DUEL.over != 0) {
        return;
    }
    DUEL.over = 1;
    winner = WIN_LOCAL;
    unused = 0;
    localPlayer = DUEL_INFO.localPlayer;
    if (loser == localPlayer) {
        winner = WIN_OTHER;
    }
    DUEL.winner = winner;
    Ov002_QueueCommand((u16)((loser != 0 ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_LOSE_DUEL),
            RESULT_PLAYER_LOSS,
            unused, unused);
}
