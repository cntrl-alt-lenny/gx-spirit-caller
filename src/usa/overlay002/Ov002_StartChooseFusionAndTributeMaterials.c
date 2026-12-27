#include "../game/ov002_effect_steps.h"

extern void func_ov002_021dea38(int, int);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_SlotMatchesFusionRequirement(int, int, int);
extern int Ov002_GetFusionMaterialCount(int fusionId);
extern int Ov002_GetFusionMaterialRequirement(int key, int idx);
extern void Ov002_StartKind10SlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);

int Ov002_StartChooseFusionAndTributeMaterials(Ov002Effect *effect) {
    switch (EFFECTS.startState) {
    case 0:
        Ov002_ShowPrompt(effect->player, MSG_SUMMON_FROM_FUSION_DECK);
        EFFECTS.startState++;
        return 0;
    case 1:
        Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE, effect->id, 0);
        func_ov002_021e2a4c();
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
        Ov002_StartKind10SlotSelection(effect->player, 1, (int)Ov002_EffectFitsSlot);
        EFFECTS.startState++;
        return 0;
    case 4:
        if (Ov002_IsTargetPicked() != 0) {
            int idx, base, i, player, id, n;
            id = effect->targets[0];
            player = DUEL.selectedPlayer;
            base = DUEL.selectedArea;
            idx = DUEL.selectedIndex;
            n = Ov002_GetFusionMaterialCount(id);
            for (i = 0; i < n; i++) {
                if (!(effect->targets[1] & (1 << i))) {
                    if (Ov002_SlotMatchesFusionRequirement(Ov002_GetFusionMaterialRequirement(id, i), player, base + idx) != 0) {
                        effect->targets[1] |= 1 << i;
                        break;
                    }
                }
            }
            func_ov002_021dea38(player, base + idx);
            effect->targets[2]++;
            if (effect->targets[2] >= n - 1) {
                EFFECTS.startState++;
                return 0;
            }
        }
        EFFECTS.startState--;
        return 0;
    case 5:
        func_ov002_021dea38(effect->player, effect->slot);
        func_ov002_021e2b6c();
        EFFECTS.startState++;
        return 0;
    default:
        return 1;
    }
}
