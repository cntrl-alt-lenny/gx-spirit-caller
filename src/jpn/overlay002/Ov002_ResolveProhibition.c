#include "../game/ov002_chain.h"

extern void Ov002_RefreshProhibitionExceptions(int player, int slot);

int Ov002_ResolveProhibition(Ov002Effect *self) {
    if (self->effectNegated) {
        return 0;
    }
    if (self->copy != COPY(SLOT(self->player, self->slot).card)) {
        return 0;
    }
    Ov002_RefreshProhibitionExceptions(self->player, self->slot);
    return 0;
}
