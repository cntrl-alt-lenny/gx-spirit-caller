#include "../game/scene2d.h"
#include "../game/ov002_turn.h"
#include "game/ov002_result.h"

/* DUEL_INFO.startingPlayer goes back to gSharedState.firstPlayer after the duel. These values make
 * the next scene decide who begins, as FIRST_PLAYER_... in ov003_core.h. */
enum { PICK_WINNER = 2, PICK_PLAYER_SAYS, PICK_OPPONENT_SAYS };

extern u32 gSharedState_DuelWinsInMatch[];

/* A single duel only records its result. A match ends with two wins or RESULT_MATCH_WIN. After its
 * third game, or when no time is left, more wins decide; a tie is a draw only without a time limit.
 * Until then no result is set: after a lost game the loser says who begins, after a drawn one
 * the next scene plays for it. */
void Ov002_RecordDuelResult(int result, int reason) {
    int isMatch = 1;

    if (gSharedState.duelType != 1 && gSharedState.duelType != 2) {
        isMatch = 0;
    }
    if (isMatch == 0) {
        gSharedState.duelResult = result;
        return;
    }
    switch (result) {
    case WIN_LOCAL:
        if (++gSharedState_DuelWinsInMatch[DUEL_INFO.localPlayer] >= 2 ||
                reason == RESULT_MATCH_WIN) {
            gSharedState.duelResult = WIN_LOCAL;
            return;
        }
        DUEL_INFO.startingPlayer = PICK_OPPONENT_SAYS;
        break;
    case WIN_OTHER:
        if (++gSharedState_DuelWinsInMatch[DUEL_INFO.localPlayer ^ 1] >= 2 ||
                reason == RESULT_MATCH_WIN) {
            gSharedState.duelResult = WIN_OTHER;
            return;
        }
        DUEL_INFO.startingPlayer = PICK_PLAYER_SAYS;
        break;
    default:
        DUEL_INFO.startingPlayer = PICK_WINNER;
        break;
    }
    if (gSharedState.gameNumber < 2 && gSharedState.timeLimit != 0) {
        return;
    }
    {
        int lead = gSharedState_DuelWinsInMatch[DUEL_INFO.localPlayer] -
                gSharedState_DuelWinsInMatch[DUEL_INFO.localPlayer ^ 1];

        if (lead > 0) {
            gSharedState.duelResult = WIN_LOCAL;
            return;
        }
        if (lead < 0) {
            gSharedState.duelResult = WIN_OTHER;
            return;
        }
        if (gSharedState.timeLimit < 0) {
            gSharedState.duelResult = WIN_DRAW;
        }
    }
}
