#include "../game/ov002_fusion_recipe.h"

FusionRecipe *Ov002_FindFusionRecipe(int key) {
    unsigned int i;
    for (i = 0; i < 0x60; i++) {
        if (gOv002_FusionRecipes[i].id == key) {
            return &gOv002_FusionRecipes[i];
        }
    }
    return 0;
}
