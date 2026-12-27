#include "../game/ov002_ai.h"

extern int Ov002_AiAcceptsFieldDuplicate(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_CountMonstersWithFilters(unsigned int side, int, int one);

int Ov002_AiUsesTheDarkDoor(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_AiAcceptsFieldDuplicate(effect, previous) != 0) {
        if (Ov002_CountMonstersWithFilters(1 - effect->player, 0, 1) > 0) {
            return 1;
        }
    }
    return 0;
}
