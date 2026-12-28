#ifndef GAME_OV002_AI_STATE_H_
#define GAME_OV002_AI_STATE_H_

#include "ov002_field.h"

/* The same workspace serves turn decisions, card selection and trial attacks. */
typedef struct {
    int player;
    int step;
    int substep;
    int unkC;
    int choice;                 /* 0x10, compared with a copy key in list selection */
    char pad14[0x1b8];
    int predictionReady;        /* 0x1cc */
    int ownRemoved;
    u32 otherRemoved;
    int ownRemaining;
    int otherRemaining;
    int predictedDamage;        /* 0x1e0 */
    int attackScores[MONSTER_SLOTS]; /* zero if unused, else last damage plus one */
    int direct;                 /* 0x1f8 */
    int acceptable;             /* 0x1fc: the chosen prediction was judged acceptable; a
                                 * mandatory attack may leave it 0 */
    int attackerSlot;
    int targetSlot;
    int removeAttacker;
    int removeTarget;
    int damageTaken;            /* 0x210 */
    int damage;                 /* 0x214 */
} Ov002AiState;

extern Ov002AiState gOv002_AiState;
#define AI_STATE gOv002_AiState

#endif /* GAME_OV002_AI_STATE_H_ */
