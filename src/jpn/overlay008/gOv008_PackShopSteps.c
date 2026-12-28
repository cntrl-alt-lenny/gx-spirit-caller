#include "../game/ov008_core.h"

/* The steps of the scene in order, and a 0 at the end. */
SceneStep gOv008_PackShopSteps[4] = {
    Ov008_InitPackShop,
    Ov008_UpdatePackShop,
    Ov008_FinishPackShop,
    0
};
