#include "../game/ov002_turn.h"
#include "game/card_ids.h"
#include "game/ov002_result.h"

extern int Ov002_HasExodiaInHand(int player);
extern int Ov002_HasCompleteDestinyBoard(int player);
extern int Ov002_SlotHasEffectKind(int player, int slot, int effectId, int kind);
extern int Ov002_CountMonsters(int player);

int Ov002_EvaluatePlayerWinResult(int player) {
    int other = (1 - player) & 1;
    int own;

    /* A failed draw takes precedence over the card-specific win checks. */
    if (DUEL.players[other].failedDraw != 0) {
        return RESULT_FAILED_DRAW;
    }
    own = player & 1;
    if (DUEL.players[own].failedDraw != 0) {
        return 0;
    }
    if (Ov002_HasExodiaInHand(player) != 0) {
        return RESULT_EXODIA;
    }
    if (Ov002_HasCompleteDestinyBoard(player) != 0) {
        return RESULT_DESTINY_BOARD;
    }
    if (Ov002_SlotHasEffectKind(DUEL.turnPlayer, PLAYER_EFFECTS, LAST_TURN, 5) != 0) {
        DUEL.over = 1;
        if (Ov002_CountMonsters(player) > 0) {
            return RESULT_LAST_TURN;
        }
        return 0;
    }
    if (Ov002_SlotHasEffectKind(player, PLAYER_EFFECTS, FINAL_COUNTDOWN, 1) != 0) {
        return RESULT_FINAL_COUNTDOWN;
    }
    if (DUEL.players[own].matchWinCard != 0) {
        return RESULT_MATCH_WIN;
    }
    if (DUEL.players[other].lifePoints == 0) {
        return RESULT_LIFE_POINTS;
    }
    if (DUEL.turnCount >= DUEL.timeUpTurn + 4) {
        if (DUEL.players[own].lifePoints > DUEL.players[other].lifePoints) {
            return RESULT_TIME_UP;
        }
    }
    return 0;
}
