#include "../game/ov002_ai.h"

extern int func_ov002_021b9d20(int bit0, int b1_5);
extern int Ov002_AiHasFittingOpposingSlot(Ov002Effect *effect, Ov002Effect *);

int Ov002_AiUsesCard6250(Ov002Effect *effect, Ov002Effect *previous) {
    effect->targets[2] = func_ov002_021b9d20(effect->player, effect->slot);
    return Ov002_AiHasFittingOpposingSlot(effect, previous);
}
