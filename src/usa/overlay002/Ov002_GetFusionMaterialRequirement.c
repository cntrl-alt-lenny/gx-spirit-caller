#include "game/ov002_decision_cards.h"
#include <nitro/types.h>

#include "../game/ov002_fusion_recipe.h"

int Ov002_GetFusionMaterialRequirement(int key, int idx)
{
    FusionRecipe *e;
    switch (key) {
    case 0x157e:
        return 1;
    case ELEMENTAL_HERO_ERIKSHIELER:
        switch (idx) {
        case 0: return ELEMENTAL_HERO_AVIAN;
        case 1: return ELEMENTAL_HERO_BURSTINATRIX;
        case 2: return ELEMENTAL_HERO_CLAYMAN;
        case 3: return ELEMENTAL_HERO_BUBBLEMAN;
        }
        break;
    }
    e = Ov002_FindFusionRecipe(key);
    if (e == 0) {
        return 0;
    }
    switch (idx) {
    case 0: return e->materials[0];
    case 1: return e->materials[1];
    case 2: return e->materials[2];
    }
    return 0;
}
