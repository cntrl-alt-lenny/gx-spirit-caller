#include "../game/ov002_effect_steps.h"

extern int Ov002_StartMarkOncePerTurn(int effect, int);
extern int Ov002_StartDiscardCost(int effect, int);

int Ov002_StartMarkUseAndPayDiscardCost(int effect, int previous) {
    if (Ov002_StartMarkOncePerTurn(effect, previous) == 0) {
        return 0;
    }
    return Ov002_StartDiscardCost(effect, previous) != 0;
}
