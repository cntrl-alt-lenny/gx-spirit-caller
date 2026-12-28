#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov002_SlotMatchesFusionRequirement(int requirement, int player, int slot);
extern int Ov002_GetFusionMaterialCount(int fusionId);
extern int Ov002_GetFusionMaterialRequirement(int key, int idx);

/* The monster can be tributed for a requirement of the Fusion Monster in targets[0] that is still
 * open. targets[1] has a bit for each requirement met. Opposing monsters must be face-up. */
int Ov002_FitsSlotTributeForFusion(Ov002Effect *effect, int player, int slot) {
    int i, fusionId, metMask, count;

    if (Ov002_CanTribute(effect->player, player, slot) != 0) {
        if (effect->player == player || ACTIVE(PLAYER_OFFSET(player), slot) != 0) {
            fusionId = effect->targets[0];
            metMask = effect->targets[1];
            count = Ov002_GetFusionMaterialCount(fusionId);
            for (i = 0; i < count; i++) {
                if (!(metMask & (1 << i))) {
                    if (Ov002_SlotMatchesFusionRequirement(
                                Ov002_GetFusionMaterialRequirement(fusionId, i), player, slot) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
