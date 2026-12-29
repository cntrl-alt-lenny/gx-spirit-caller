#include "../game/ov002_effect_steps.h"
#include "../game/ov002_events.h"
#include "../game/ov002_fusion_recipe.h"
#include "../game/ov002_fusion_rules.h"
#include "../game/ov002_leave_field.h"

/* Choose a Fusion Monster, then tribute its materials: all but one from the field, and the card of
 * the effect itself. targets holds the chosen ID, a bit for each requirement met, and the number of
 * tributes from the field. */
int Ov002_StartChooseFusionAndTributeMaterials(Ov002Effect *effect) {
    switch (EFFECTS.startState) {
    case 0:
        Ov002_ShowPrompt(effect->player, MSG_SUMMON_FROM_FUSION_DECK);
        EFFECTS.startState++;
        return 0;
    case 1:
        Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE, effect->id, 0);
        Ov002_BeginEventGroup();
        EFFECTS.startState++;
        return 0;
    case 2:
        effect->targets[0] = Ov002_GetChosenListCard()->id;
        effect->targets[1] = 0;
        effect->targets[2] = 0;
        Ov002_ShowPrompt(effect->player, MSG_CHOOSE_TRIBUTE);
        EFFECTS.startState++;
        return 0;
    case 3:
        Ov002_StartKind10SlotSelection(effect->player, 1, Ov002_EffectFitsSlot);
        EFFECTS.startState++;
        return 0;
    case 4:
        if (Ov002_IsTargetPicked() != 0) {
            int index, area, i, player, fusionId, materialCount;
            fusionId = effect->targets[0];
            player = DUEL.selectedPlayer;
            area = DUEL.selectedArea;
            index = DUEL.selectedIndex;
            materialCount = Ov002_GetFusionMaterialCount(fusionId);
            for (i = 0; i < materialCount; i++) {
                if (!(effect->targets[1] & (1 << i))) {
                    if (Ov002_SlotMatchesFusionRequirement(
                                Ov002_GetFusionMaterialRequirement(fusionId, i), player,
                                area + index) != 0) {
                        effect->targets[1] |= 1 << i;
                        break;
                    }
                }
            }
            Ov002_TributeOwnSlot(player, area + index);
            effect->targets[2]++;
            if (effect->targets[2] >= materialCount - 1) {
                EFFECTS.startState++;
                return 0;
            }
        }
        EFFECTS.startState--;
        return 0;
    case 5:
        Ov002_TributeOwnSlot(effect->player, effect->slot);
        Ov002_EndEventGroup();
        EFFECTS.startState++;
        return 0;
    default:
        return 1;
    }
}
