#include "../game/ov002_battle.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_turn.h"

/* Runs the battle from step 6, without the steps before it. Returns 1 once step 9 is reached. */
int Ov002_RunDamageStepRequest(int player, int setAttackUsed) {
    switch (DUEL.requestState) {
    case 0:
        DUEL.battleStep = 6;
        DUEL.battleStepState = 1;
        Ov002_QueueSetDuelFlag(0, 1);
        Ov002_QueueSetPlayerFlag(player, 19, 1);
        if (setAttackUsed != 0) {
            Ov002_QueueCommand((u16)((BATTLE.player != 0 ? DUEL_CMD_PLAYER_BIT : 0) |
                    DUEL_CMD_SET_ATTACK_USED), (u16)BATTLE.slot, 1, 0);
        }
        BATTLE.shortRoute = 1;
        DUEL.requestState++;
        break;
    case 1:
        Ov002_RunBattleStep(player);
        return DUEL.battleStep >= 9;
    }
    return 0;
}
