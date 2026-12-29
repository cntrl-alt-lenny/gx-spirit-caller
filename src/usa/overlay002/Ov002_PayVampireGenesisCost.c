#include "../game/ov002_summon.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_field_selection.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_summon_materials.h"

int Ov002_PayVampireGenesisCost(void) {
    switch (SUMMON.phase) {
    case 0:
        if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(SUMMON.player, SUMMON.card, Ov002_FilterRequiredSummonMonster);
        } else {
            Ov002_ShowPrompt(SUMMON.player, 0x7e);
            Ov002_StartKind7LocalSelection(Ov002_FilterRequiredSummonMonster);
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked() == 0) {
            return -1;
        }
        Ov002_RemoveOwnSlotFromPlay(TURN.selectedPlayer, TURN.selectedArea + TURN.selectedIndex, 0);
        gOv002_Summon_Phase.phase++;
        return 0;
    case 2:
        return 1;
    }
    return 0;
}
