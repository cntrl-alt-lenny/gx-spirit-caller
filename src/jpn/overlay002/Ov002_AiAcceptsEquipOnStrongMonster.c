#include "../game/ov002_ai.h"

extern int Ov002_AiAcceptsFieldDuplicate(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_AiHasEquipTargetWith1300Attack(Ov002Effect *effect, Ov002Effect *);

int Ov002_AiAcceptsEquipOnStrongMonster(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_AiAcceptsFieldDuplicate(effect, previous) != 0) {
        if (Ov002_AiHasEquipTargetWith1300Attack(effect, previous) != 0) {
            return 1;
        }
    }
    return 0;
}
