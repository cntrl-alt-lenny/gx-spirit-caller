#ifndef GAME_OV002_FUSION_RECIPE_H_
#define GAME_OV002_FUSION_RECIPE_H_

typedef struct FusionRecipe {
    unsigned short id;
    unsigned short materials[3];
} FusionRecipe;

extern FusionRecipe gOv002_FusionRecipes[96];
FusionRecipe *Ov002_FindFusionRecipe(int key);

#endif
