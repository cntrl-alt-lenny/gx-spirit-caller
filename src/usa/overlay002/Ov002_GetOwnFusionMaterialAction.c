#include "../game/ov002_chain.h"
#include "../game/ov002_fusion_rules.h"

/* Only the acting side of the current effect can use its cards as materials. */
int Ov002_GetOwnFusionMaterialAction(int player, int area, int index) {
    Ov002Effect *effect = EFFECTS.effect;

    if (player == (effect->player ^ effect->swapPlayer)) {
        return Ov002_GetHandOrFieldFusionAction(player, area, index);
    }
    return 0;
}
