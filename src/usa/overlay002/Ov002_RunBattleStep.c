#include "../game/ov002_tables.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_battle.h"

int Ov002_RunBattleStep(int player)
{
    Ov002PlayerStep fn = gOv002_BattleSteps[gOv002_Duel.battleStep];
    if (fn != 0) {
        if (fn(player)) {
            gOv002_Duel.battleStepState = 0;
            gOv002_Duel.battleStep = gOv002_Duel.battleStep + 1;
        }
        return 0;
    }
    return 1;
}
