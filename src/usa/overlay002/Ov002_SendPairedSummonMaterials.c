#include "game/ov002_choice_ids.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_events.h"
#include "../game/ov002_field_selection.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_summon_materials.h"

int Ov002_SendPairedSummonMaterials(void) {
    if (!SUMMON.specialSummon) {
        return Ov002_ChooseSummonTributes();
    }
    switch (SUMMON.phase) {
    case 0:
        SUMMON.count = 0;
        Ov002_ShowPrompt(SUMMON.player, MSG_SEND_TO_GRAVE);
    case 2:
        if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(SUMMON.player, SUMMON.card, Ov002_FilterPairedSummonMaterial);
        } else {
            Ov002_StartKind7LocalSelection(Ov002_FilterPairedSummonMaterial);
        }
        SUMMON.phase++;
        return 0;
    case 1:
    case 3:
        if (!Ov002_IsTargetPicked()) {
            return -1;
        }
        SUMMON.list[SUMMON.count++] =
                (u8)DUEL.selectedPlayer | ((u8)(DUEL.selectedArea + DUEL.selectedIndex) << 8);
        SUMMON.phase++;
        return 0;
    case 4:
        Ov002_BeginEventGroup();
        Ov002_SendSlotToGraveBySourceCardId((u8)SUMMON.list[0], (u8)(SUMMON.list[0] >> 8), 0, 0);
        Ov002_SendSlotToGraveBySourceCardId((u8)SUMMON.list[1], (u8)(SUMMON.list[1] >> 8), 0, 0);
        Ov002_EndEventGroup();
        SUMMON.count = 0;
        SUMMON.phase++;
        return 0;
    case 5:
        return 1;
    }
    return 0;
}
