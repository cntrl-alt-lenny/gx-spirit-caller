#include "../game/ov002_ai.h"

extern int Ov002_CountSpellsAndTraps(int a);
extern int Ov002_AiCanReplaceDifferentFieldSpell(Ov002Effect *effect, Ov002Effect *);

int Ov002_AiUsesHarpiesHuntingGround(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CountSpellsAndTraps(1 - effect->player) == 0) {
        return 0;
    }
    return Ov002_AiCanReplaceDifferentFieldSpell(effect, previous);
}
