#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Ov002_DestroySlot(void *, int, int);

int func_ov002_02223c58(Ov002Effect *effect) {
    if (BATTLE.shortRoute != 0) {
        return 0;
    }
    Ov002_DestroySlot(effect, BATTLE.other, BATTLE.otherSlot);
    return 0;
}
