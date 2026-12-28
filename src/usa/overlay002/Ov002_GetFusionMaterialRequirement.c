#include <nitro/types.h>

#include "../game/ov002_fusion_recipe.h"

int Ov002_GetFusionMaterialRequirement(int key, int idx)
{
    FusionRecipe *e;
    switch (key) {
    case 0x157e:
        return 1;
    case 0x19ef:
        switch (idx) {
        case 0: return 0x18a6;
        case 1: return 0x18a7;
        case 2: return 0x18a8;
        case 3: return 0x18f9;
        }
        break;
    }
    e = Ov002_FindFusionRecipe(key);
    if (e == 0)
        return 0;
    switch (idx) {
    case 0: return e->materials[0];
    case 1: return e->materials[1];
    case 2: return e->materials[2];
    }
    return 0;
}
