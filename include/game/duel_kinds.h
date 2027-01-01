#ifndef GAME_DUEL_KINDS_H_
#define GAME_DUEL_KINDS_H_

/* SharedState.duelType */
enum { DUEL_SINGLE, DUEL_MATCH, DUEL_TIEBREAKER, DUEL_PUZZLE };

/* SharedState.controls: who plays. ov003_core.h has the same names. */
enum { CONTROL_PLAYER, CONTROL_COMPUTER, CONTROL_REMOTE };

#endif /* GAME_DUEL_KINDS_H_ */
