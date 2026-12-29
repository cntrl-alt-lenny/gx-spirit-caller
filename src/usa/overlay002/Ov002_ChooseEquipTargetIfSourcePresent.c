#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "ov002_core.h"
#include "../game/ov002_choose_targets.h"

struct Slot440 {
    unsigned int id : 13;
    unsigned int lo : 1;
    unsigned int _m : 8;
    unsigned int hi : 8;
};

int Ov002_ChooseEquipTargetIfSourcePresent(Ov002Effect *self, Ov002Effect *a) {
    struct Slot440 *s;

    if (self->event == 2)
        return 1;
    s = (struct Slot440 *)((char *)&gOv002_Duel + (self->player & 1) * 0x868 +
            0x30 + self->slot * 20);
    if (self->copy != s->hi * 2 + s->lo)
        return 1;
    return Ov002_ChooseEquipTarget(self, a);
}
