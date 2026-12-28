#include "../game/ov002_effect.h"

typedef unsigned short u16;
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int Ov002_ResolveReviveSelf(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveMarkPlayerOrReviveSelf(Ov002Effect *self, Ov002Effect *unused1) {
    if (self->event != 2) {
        Ov002_AddPlayerEffect(self->player, self->id, 0x11, self->copy);
        return 0;
    }
    return Ov002_ResolveReviveSelf(self, unused1);
}
