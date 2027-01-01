#ifndef GAME_OV002_FUSION_RECIPE_H_
#define GAME_OV002_FUSION_RECIPE_H_

typedef struct FusionRecipe {
    unsigned short id;
    unsigned short materials[3];
} FusionRecipe;

enum { FUSION_RECIPES = 96 };
extern FusionRecipe gOv002_FusionRecipes[FUSION_RECIPES];
FusionRecipe *Ov002_FindFusionRecipe(int key);

int Ov002_GetFusionMaterialCount(int fusionId); /* number of materials */
int Ov002_GetFusionMaterialRequirement(int key, int idx);

#endif
