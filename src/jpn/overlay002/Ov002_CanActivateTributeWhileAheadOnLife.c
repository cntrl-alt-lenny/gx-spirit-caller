/* In phase 2, require a valid tribute and strictly more life points than the opponent. */
#include "ov002_core.h"

typedef unsigned short u16;
struct S02207e94F2 { u16 bit0 : 1; u16 f1_5 : 5; u16 pad : 10; };
struct S02207e94 { char pad0[2]; struct S02207e94F2 f2; };

extern char data_ov002_022cf08c[];
extern int Ov002_CanTribute(int self, int player, int slot);

int Ov002_CanActivateTributeWhileAheadOnLife(struct S02207e94 *self) {
    if (D016C->f_cf8 != 2)
        return 0;
    if (Ov002_CanTribute(self->f2.bit0, self->f2.bit0, self->f2.f1_5) == 0)
        return 0;
    return *(int *)(data_ov002_022cf08c + (self->f2.bit0 & 1) * 0x868) >
           *(int *)(data_ov002_022cf08c + ((1 - self->f2.bit0) & 1) * 0x868);
}
