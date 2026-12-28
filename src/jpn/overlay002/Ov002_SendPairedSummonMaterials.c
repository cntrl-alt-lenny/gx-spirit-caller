#include "game/ov002_choice_ids.h"
#include "../game/ov002_summon.h"

extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_SendSlotToGraveByCardId(int p, int slot, int q, unsigned short v);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_ChooseSummonTributes(void);
extern int Ov002_FilterPairedSummonMaterial(int player, int area, int offset);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);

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
        Ov002_SendSlotToGraveByCardId((u8)SUMMON.list[0], (u8)(SUMMON.list[0] >> 8), 0, 0);
        Ov002_SendSlotToGraveByCardId((u8)SUMMON.list[1], (u8)(SUMMON.list[1] >> 8), 0, 0);
        Ov002_EndEventGroup();
        SUMMON.count = 0;
        SUMMON.phase++;
        return 0;
    case 5:
        return 1;
    }
    return 0;
}
