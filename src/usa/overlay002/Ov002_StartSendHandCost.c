#include "../game/ov002_effect_steps.h"

extern int Ov002_GetHandSendCostCount(Ov002Effect *p);
extern void Ov002_RequestSendHandAsCost(int player, int count, int monstersOnly, int spellsOnly);

int Ov002_StartSendHandCost(Ov002Effect *effect) {
    int n = Ov002_GetHandSendCostCount(effect);

    if (n > 0) {
        Ov002_RequestSendHandAsCost(effect->player, n, 0, 0);
    }
    return 1;
}
