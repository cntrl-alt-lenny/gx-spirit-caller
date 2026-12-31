#include <nitro/types.h>
#include "game/card_ids.h"

#include "../game/ov002_fusion_recipe.h"

/* Returns the number of materials of the Fusion Monster. Two have a fixed count here; any other
 * gives 0 without a recipe. */
int Ov002_GetFusionMaterialCount(int fusionId)
{
    FusionRecipe *recipe;
    switch (fusionId) {
    case 0x157e: return 5;
    case ELEMENTAL_HERO_ERIKSHIELER: return 4;
    }
    recipe = Ov002_FindFusionRecipe(fusionId);
    if (recipe == 0) {
        return 0;
    }
    if (recipe->materials[2] != 0) {
        return 3;
    }
    return 2;
}
