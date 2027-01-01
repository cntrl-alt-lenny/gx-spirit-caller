#ifndef GAME_OV002_RESULT_H_
#define GAME_OV002_RESULT_H_

/* Each player's result records the reason. DUEL.winner records the winning side. */
enum {
    RESULT_LIFE_POINTS = 1,
    RESULT_FAILED_DRAW,
    RESULT_EXODIA,
    RESULT_DESTINY_BOARD,
    RESULT_YATA_LOCK,               /* the computer gives up when Yata-Garasu locks it */
    RESULT_LAST_TURN,
    RESULT_FINAL_COUNTDOWN,
    RESULT_MATCH_WIN,
    RESULT_TIME_UP,
    RESULT_SURRENDER,
    RESULT_PLAYER_LOSS              /* Ov002_EndDuelWithPlayerLoss; no surrender banner */
};

#endif /* GAME_OV002_RESULT_H_ */
