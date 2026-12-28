#include "../game/ov002_effect.h"
extern int Ov002_ChooseListTarget(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_ChooseCyberdarkKeel(Ov002Effect *self, Ov002Effect *arg) {
    if (self->event != 6) return 1;
    return Ov002_ChooseListTarget(self, arg);
}
