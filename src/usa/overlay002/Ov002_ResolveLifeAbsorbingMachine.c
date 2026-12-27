#include "game/ov002_areas.h"

/* Ov002_ResolveLifeAbsorbingMachine: The pool word is a FUNCTION pointer, not data. */

typedef unsigned short u16;

struct S02221af8 {
    u16 f0;
    u16 bit0 : 1;
    u16 rest : 15;
};

extern int func_ov002_022219c8(void *self, void *arg1);
extern void *Ov002_FindSlotNodeWhere(int player, int slot, void *test, struct S02221af8 *context);

int Ov002_ResolveLifeAbsorbingMachine(struct S02221af8 *self) {
    Ov002_FindSlotNodeWhere(self->bit0, PLAYER_EFFECTS, (void *)func_ov002_022219c8, self);
    return 0;
}
