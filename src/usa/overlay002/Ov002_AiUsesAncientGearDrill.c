#include "../game/ov002_ai.h"

extern int Ov002_AiCanPayDiscard(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_AiHasListableCards(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_AiUsesAncientGearDrill(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_AiCanPayDiscard(effect, previous) == 0) {
        return 0;
    }
    return Ov002_AiHasListableCards(effect, previous);
}
