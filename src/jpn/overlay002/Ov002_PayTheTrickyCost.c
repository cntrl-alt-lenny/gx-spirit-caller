#include "../game/ov002_summon.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_field_selection.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_summon_materials.h"

int Ov002_PayTheTrickyCost(void) {
    if (SUMMON.specialSummon) {
        switch (SUMMON.phase) {
        case 0: {
            u32 player = SUMMON.player;
            if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
                Ov002_AiPickTarget((int)player, SUMMON.card, Ov002_FilterTheTrickyDiscard);
            } else {
                Ov002_ShowPrompt((int)player, 0xeb);
                Ov002_StartKind7LocalSelection(Ov002_FilterTheTrickyDiscard);
            }
            gOv002_Summon_Phase.phase++;
            return 0;
        }
        case 1:
            if (Ov002_IsTargetPicked()) {
                Ov002_DiscardHandCardAsCost(DUEL.selectedPlayer, DUEL.selectedIndex);
                break;
            }
            gOv002_Summon_Phase.phase--;
            return 0;
        }
        return 1;
    }
    return Ov002_ChooseSummonTributes();
}
