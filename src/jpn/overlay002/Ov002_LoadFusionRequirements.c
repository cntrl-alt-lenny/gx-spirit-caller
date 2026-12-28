#include "../game/ov002_fusion_effect.h"

extern int Ov002_GetFusionMaterialRequirement(int key, int idx);

void Ov002_LoadFusionRequirements(void) {
    int max;
    int i;

    i = 0;
    max = MONSTER_SLOTS;
    for (; i < ((int)FUSION.required > MONSTER_SLOTS ? max : (int)FUSION.required); i++) {
        FUSION.materialCodes[i] =
                Ov002_GetFusionMaterialRequirement(FUSION.fusionId, i);
    }
}
