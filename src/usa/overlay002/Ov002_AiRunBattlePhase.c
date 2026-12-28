#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"

extern int Ov002_CanStillEnterBattlePhase(int player);
extern int Ov002_CanFinishAttacking(int player);
extern int Ov002_AiChooseAttacker(int player, int mandatory);
extern int Ov002_AiTryBattleCards(int player, int willAttack);
extern void Ov002_RecordEvent(int event, unsigned int details);
extern int Ov002_RunBattleStep(int player);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);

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
