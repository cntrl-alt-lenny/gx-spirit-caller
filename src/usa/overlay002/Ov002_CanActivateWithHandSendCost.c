#include "../game/ov002_effect_steps.h"

extern int Ov002_GetHandSendCostCount(Ov002Effect *);
extern int Ov002_HasSendableHandCost(unsigned int player, int remaining, unsigned int excluded,
        unsigned int check,
        unsigned int kind);

int Ov002_CanActivateWithHandSendCost(Ov002Effect *effect) {
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        int n = Ov002_GetHandSendCostCount(effect);
        if (Ov002_HasSendableHandCost(effect->player, n, effect->copy, 0, 0) == 0) {
            return 0;
        }
    }
    return 1;
}
