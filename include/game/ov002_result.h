#ifndef GAME_OV002_RESULT_H_
#define GAME_OV002_RESULT_H_

/* Each player's result records the reason. DUEL.winner records the winning side. */
enum {
    RESULT_LIFE_POINTS = 1,
    RESULT_FAILED_DRAW,
    RESULT_EXODIA,
    RESULT_DESTINY_BOARD,
    RESULT_LAST_TURN = 6,
    RESULT_FINAL_COUNTDOWN,
    RESULT_MATCH_WIN,
    RESULT_TIME_UP,
    RESULT_SURRENDER
};

#endif /* GAME_OV002_RESULT_H_ */
