#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Ov002_CanTribute(int self, int player, int slot);
extern int Ov002_SlotMatchesFusionRequirement(int, int, int);
extern int Ov002_GetFusionMaterialCount(int fusionId);
extern int Ov002_GetFusionMaterialRequirement(int key, int idx);

int func_ov002_021f117c(Ov002Effect *effect, int player, int slot) {
    int i, key, mask, count;

    if (Ov002_CanTribute(effect->player, player, slot) != 0) {
        if (effect->player == player || ACTIVE(PLAYER_OFFSET(player), slot) != 0) {
            key = effect->targets[0];
            mask = effect->targets[1];
            count = Ov002_GetFusionMaterialCount(key);
            for (i = 0; i < count; i++) {
                if (!(mask & (1 << i))) {
                    if (Ov002_SlotMatchesFusionRequirement(Ov002_GetFusionMaterialRequirement(key, i), player, slot) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
