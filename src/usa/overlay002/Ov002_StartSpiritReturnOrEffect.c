#include "../game/ov002_effect.h"

extern int Ov002_StartOptionalActivation(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_StartSpiritReturnOrEffect(Ov002Effect *self, Ov002Effect *arg) {
    if (self->category == 1 && self->event == 5) {
        return 1;
    }
    switch (self->id) {
    case 0x1503:
        return Ov002_StartOptionalActivation(self, arg);
    }
    return 1;
}
