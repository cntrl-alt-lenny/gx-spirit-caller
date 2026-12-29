#include "../game/ov002_ai.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiUsesCard5757(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CountMonsters(1 - effect->player) == 0) {
        return 0;
    }
    return Ov002_AiHasListableCards(effect, previous);
}
