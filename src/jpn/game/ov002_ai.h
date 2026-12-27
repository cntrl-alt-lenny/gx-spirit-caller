#ifndef GAME_OV002_AI_H_
#define GAME_OV002_AI_H_

#include "ov002_ai_state.h"
#include "ov002_chain.h"

/* Each half of a target mask covers one player's field. */
enum { AI_MASK_SHIFT = 16, AI_MAIN_TWO_STEP = 7 };
enum { AI_BEHIND = -2, AI_AHEAD = 2, AI_EVEN = 0, AI_FACING_2000_ATK = -4 };
enum {
    AI_STAT_LEVEL = 4, AI_STAT_ATTACK = 5, AI_STAT_DEFENCE = 6,
    AI_STAT_BASE_ATTACK = 7, AI_STAT_WORDS = 11
};
enum { AI_ATTACK_POSITION = 0, AI_DEFENCE_POSITION = 1, AI_UNDECIDED = -1 };
enum { AI_TARGET_ACTION = 11 };

typedef int (*Ov002AiFilter)(int player, int area, int index);
typedef int (*Ov002AiScore)(int player, int slot);

typedef struct {
    u32 cardId;
    int (*test)(Ov002Effect *effect, Ov002Effect *previous);
} Ov002AiRule;                  /* 8 bytes, checked in table order */

#endif /* GAME_OV002_AI_H_ */
