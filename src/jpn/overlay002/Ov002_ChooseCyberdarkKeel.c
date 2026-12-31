#include "../game/ov002_effect.h"
#include "../game/ov002_choose_targets.h"

int Ov002_ChooseCyberdarkKeel(Ov002Effect *self, Ov002Effect *arg) {
    if (self->event != 6) {
        return 1;
    }
    return Ov002_ChooseListTarget(self, arg);
}
