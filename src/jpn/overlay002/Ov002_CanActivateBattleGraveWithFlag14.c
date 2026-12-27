#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern char data_ov002_022d0170[];

int Ov002_CanActivateBattleGraveWithFlag14(Ov002Effect *effect) {
    int eventValue;
    unsigned recordOffset;
    Ov002CardRecord *e;
    if (effect->event == 22) {
        eventValue = effect->value;
        if (((unsigned)(eventValue << 17) >> 31) == 0) {
            return 0;
        }
        if (((unsigned)(eventValue << 9) >> 28) != 0xe) {
            return 0;
        }
        recordOffset = (unsigned)(eventValue << 23) >> 21;
        e = (Ov002CardRecord *)(data_ov002_022d0170 + recordOffset);
        return Card_IsMonster((int)e->id) != 0 ? 1 : 0;
    }
    return 0;
}
