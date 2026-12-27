#include "../game/ov002_effect_steps.h"

extern int Ov002_FindCard(int copy);
extern u16 data_ov002_022d0170[];

int Ov002_CanActivateReturnRemovedCopy(Ov002Effect *effect) {
    unsigned int category = effect->category;

    if (category != OFF_FIELD_TRIGGER) {
        return 0;
    }
    unsigned int copy = effect->value >> 3;
    int location = Ov002_FindCard(copy);
    u16 low = (u16)location;

    if (((low >> 8) & 0xff) != REMOVED) {
        goto ret0;
    }
    {
        if (copy == effect->copy) {
            u16 id = *(u16 *)((char *)data_ov002_022d0170 + copy * 4);
            u16 cardId = effect->id;
            if (cardId != (((unsigned int)(id << 19)) >> 19)) {
                return 0;
            }
        }
    }
    return 1;
ret0:
    return 0;
}
