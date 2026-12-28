#include "../game/ov002_ai.h"

extern int Ov002_CountCopyEffects(int copy, int effectId);
extern int Ov002_AiHasListableCards(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_CountMonsters(int player);

int Ov002_AiUsesCard5189(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CountCopyEffects(effect->copy, effect->id) < 3) {
        return Ov002_AiHasListableCards(effect, previous);
    }
    return Ov002_CountMonsters(1 - effect->player) > 1;
}
