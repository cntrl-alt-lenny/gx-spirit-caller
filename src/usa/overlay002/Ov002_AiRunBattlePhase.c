#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_attack.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_events.h"
#include "../game/ov002_prediction.h"
#include "../game/ov002_queue.h"

int Ov002_AiRunBattlePhase(void) {
    int player = DUEL.turnPlayer;

    switch (AI_STATE.substep) {
    case 0:
        if (!Ov002_CanStillEnterBattlePhase(player)) {
            return 1;
        }
        if (Ov002_CanFinishAttacking(player)) {
            if (!Ov002_AiChooseAttacker(player, 0)) {
                return 1;
            }
        }
        if (Ov002_AiTryBattleCards(player, 1)) {
            return 0;
        }
        DUEL.battleStep = 0;
        DUEL.battleStepState = 0;
        AI_STATE.substep++;
        break;
    case 1:
        Ov002_RecordEvent(EVENT_TO_BATTLE, 0);
        AI_STATE.substep++;
        break;
    case 2:
        if (Ov002_RunBattleStep(player)) {
            if (DUEL.endAfterBattle) {
                return 1;
            }
            AI_STATE.substep++;
        }
        break;
    case 3:
        Ov002_QueueCommand((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_ENTER_MAIN_PHASE_TWO, 0, 0,
                0);
        return 1;
    }
    return 0;
}
