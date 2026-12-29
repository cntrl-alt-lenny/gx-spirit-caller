#include "../game/ov002_ai.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiUsesTheDarkDoor(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_AiAcceptsFieldDuplicate(effect, previous) != 0) {
        if (Ov002_CountMonstersWithFilters(1 - effect->player, 0, 1) > 0) {
            return 1;
        }
    }
    return 0;
}
