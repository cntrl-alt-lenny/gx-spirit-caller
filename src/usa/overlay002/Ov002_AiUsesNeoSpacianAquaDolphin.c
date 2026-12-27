#include "../game/ov002_ai.h"

extern int Ov002_AiGetHighestEligibleAttack(unsigned int player, int skipSlot, int mode);
extern int Ov002_AiCanPayDiscard(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_AiUsesNeoSpacianAquaDolphin(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_AiGetHighestEligibleAttack(effect->player, ~0, 0) < 2000) {
        return 0;
    }
    return Ov002_AiCanPayDiscard(effect, previous);
}
