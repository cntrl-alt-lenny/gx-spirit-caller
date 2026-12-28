#include "../game/ov002_ai.h"

extern int Ov002_CountMonsters(int player);
extern int Ov002_AiHasListableCards(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_AiUsesCard5757(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CountMonsters(1 - effect->player) == 0) {
        return 0;
    }
    return Ov002_AiHasListableCards(effect, previous);
}
