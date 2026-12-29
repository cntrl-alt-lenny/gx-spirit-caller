#include "../game/ov002_effect_steps.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_request.h"
#include "../game/ov002_start_effect.h"

int Ov002_StartSendHandCost(Ov002Effect *effect) {
    int n = Ov002_GetHandSendCostCount(effect);

    if (n > 0) {
        Ov002_RequestSendHandAsCost(effect->player, n, 0, 0);
    }
    return 1;
}
