#ifndef GAME_OV002_PREDICTION_H_
#define GAME_OV002_PREDICTION_H_

#include "ov002_ai.h"

enum { AI_DIRECT_TARGET = MONSTER_SLOTS, AI_SIMULATE = -1 };
enum { NORMAL_SUMMON_MASK = 0x10, SET_MONSTER_MASK = 0x40 };

/* The prediction copied to AI_STATE.direct and the seven words after it. */
typedef struct {
    int direct;
    int acceptable;
    int attackerSlot;
    int targetSlot;
    int removeAttacker;
    int removeTarget;
    int damageTaken;
    int damageDealt;
} Ov002AttackPrediction;

extern Ov002AttackPrediction gOv002_AiState_AttackPrediction;
#define AI_ATTACK gOv002_AiState_AttackPrediction

/* Interior labels for one stat in each 11-word monster entry. */
typedef struct {
    int value;
    int skip[AI_STAT_WORDS - 1];
} Ov002CachedStat;

extern Ov002CachedStat gOv002_AiCachedFlags[][MONSTER_SLOTS];
extern Ov002CachedStat gOv002_AiCachedLevels[][MONSTER_SLOTS];
extern Ov002CachedStat gOv002_AiCachedAttacks[][MONSTER_SLOTS];
extern Ov002CachedStat gOv002_AiCachedDefences[][MONSTER_SLOTS];
#define CACHED_LEVEL(p, s) (gOv002_AiCachedLevels[p][s].value)
#define CACHED_ATTACK(p, s) (gOv002_AiCachedAttacks[p][s].value)
#define CACHED_DEFENCE(p, s) (gOv002_AiCachedDefences[p][s].value)

/* Some lookups start at the workspace base, five words before the stats. */
typedef struct {
    int skip[10];
    int value;
} Ov002WorkspaceAttack;

#define AI_ROW_BYTES (MONSTER_SLOTS * AI_STAT_WORDS * 4)
#define AI_ROW(p) ((char *)&AI_STATE + (p) * AI_ROW_BYTES)
#define AI_CACHED(row, s, stat) \
    (*(int *)((row) + (s) * (AI_STAT_WORDS * 4) + (0x14 + 4 * (stat))))

typedef Ov002Slot Ov002MonsterRow[MONSTER_SLOTS];

#endif /* GAME_OV002_PREDICTION_H_ */
