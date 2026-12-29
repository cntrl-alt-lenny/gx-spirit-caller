#include "../game/ov002_ai.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiUsesInsectBarrier(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_AiAcceptsFieldDuplicate(effect, previous) != 0) {
        if (Ov002_CountFaceUpMonstersOfType(1 - effect->player, 0xa) > 0) {
            return 1;
        }
    }
    return 0;
}
