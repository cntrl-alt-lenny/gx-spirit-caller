#include "../game/ov002_effect.h"
#include "../game/ov002_resolve_summon.h"
#include "../game/ov002_slot_effects.h"

typedef unsigned short u16;
int Ov002_ResolveMarkPlayerOrReviveSelf(Ov002Effect *self, Ov002Effect *unused1) {
    if (self->event != 2) {
        Ov002_QueueAddPlayerEffect(self->player, self->id, 0x11, self->copy);
        return 0;
    }
    return Ov002_ResolveReviveSelf(self, unused1);
}
