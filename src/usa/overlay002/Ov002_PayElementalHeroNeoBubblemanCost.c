#include "game/ov002_ai_cards.h"
#include "game/ov002_choice_ids.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_events.h"
#include "../game/ov002_field_selection.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_summon_materials.h"

int Ov002_PayElementalHeroNeoBubblemanCost(void) {
    switch (SUMMON.phase) {
    case 0:
        if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(SUMMON.player, SUMMON.card, Ov002_FilterRequiredSummonMonster);
        } else {
            Ov002_ShowPrompt(SUMMON.player, MSG_SEND_TO_GRAVE);
            Ov002_StartKind7LocalSelection(Ov002_FilterRequiredSummonMonster);
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    case 1: {
        int offset, area, player, handIndex;
        if (Ov002_IsTargetPicked() == 0) {
            return -1;
        }
        player = TURN.selectedPlayer;
        area = TURN.selectedArea;
        offset = TURN.selectedIndex;
        handIndex = Ov002_FindInHandByName(SUMMON.player, METAMORPHOSIS);
        Ov002_BeginEventGroup();
        Ov002_SendSlotToGraveBySourceCardId(player, area + offset, 0, 0);
        Ov002_SendHandCardToGrave(
                SUMMON.player, &DUEL.players[SUMMON.player & 1].hand[handIndex], 0);
        Ov002_EndEventGroup();
        gOv002_Summon_Phase.phase++;
        return 0;
    }
    case 2:
        return 1;
    }
    return 0;
}
