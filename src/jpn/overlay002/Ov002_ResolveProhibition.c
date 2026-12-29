#include "../game/ov002_chain.h"
#include "../game/ov002_recheck.h"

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
