#include "../game/ov002_ai.h"

extern int Ov002_AiAcceptsFieldDuplicate(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_AiHasOwnEquipTarget(Ov002Effect *effect, Ov002Effect *);

int Ov002_AiUsesCard5178(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_AiAcceptsFieldDuplicate(effect, previous) != 0) {
        if (Ov002_AiHasOwnEquipTarget(effect, previous) != 0) {
            return 1;
        }
    }
    return 0;
}
