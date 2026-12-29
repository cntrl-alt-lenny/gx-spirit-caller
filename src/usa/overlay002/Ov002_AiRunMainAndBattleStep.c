#include "../game/ov002_ai.h"
#include "../game/ov002_prediction.h"

extern int (*gOv002_AiTurnSteps[])(void);

/* When the handler returns zero, the next call resumes at the same substep. */
int Ov002_AiRunMainAndBattleStep(void) {
    AI_STATE.player = DUEL.turnPlayer;
    if (AI_STATE.step == 0 && DUEL.phase == MAIN_PHASE_2) {
        AI_STATE.step = AI_MAIN_TWO_STEP;
    }
    if (gOv002_AiTurnSteps[AI_STATE.step] != 0) {
        if (gOv002_AiTurnSteps[AI_STATE.step]()) {
            AI_STATE.substep = 0;
            AI_STATE.step++;
            if (DUEL.endAfterBattle != 0) {
                return 1;
            }
        }
        return 0;
    }
    return 1;
}
