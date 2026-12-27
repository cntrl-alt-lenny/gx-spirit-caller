#include "../game/ov002_ai.h"

extern int (*data_ov002_022cb8dc[])(void);

/* When the handler returns zero, the next call resumes at the same substep. */
int Ov002_AiRunMainAndBattleStep(void) {
    AI_STATE.player = DUEL.turnPlayer;
    if (AI_STATE.step == 0 && DUEL.phase == MAIN_PHASE_2) {
        AI_STATE.step = AI_MAIN_TWO_STEP;
    }
    if (data_ov002_022cb8dc[AI_STATE.step] != 0) {
        if (data_ov002_022cb8dc[AI_STATE.step]()) {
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
