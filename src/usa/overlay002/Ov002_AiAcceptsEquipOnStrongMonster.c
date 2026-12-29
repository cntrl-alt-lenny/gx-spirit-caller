#include "../game/ov002_ai.h"
#include "../game/ov002_prediction.h"

int Ov002_AiAcceptsEquipOnStrongMonster(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_AiAcceptsFieldDuplicate(effect, previous) != 0) {
        if (Ov002_AiHasEquipTargetWithAtLeast1300Attack(effect, previous) != 0) {
            return 1;
        }
    }
    return 0;
}
