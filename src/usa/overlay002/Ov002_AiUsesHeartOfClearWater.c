#include "../game/ov002_ai.h"

extern int Ov002_AiPickEquipTarget(Ov002Effect *effect, int player, int exclude, int allowFallback);
extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_AiAcceptsFieldDuplicate(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_AiUsesHeartOfClearWater(Ov002Effect *effect, Ov002Effect *previous) {
    int target = Ov002_AiPickEquipTarget(effect, effect->player, -1, 0);

    if (target >= 0) {
        if (Ov002_GetSlotAttack(effect->player, target) < 1300) {
            if (Ov002_AiAcceptsFieldDuplicate(effect, previous) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
