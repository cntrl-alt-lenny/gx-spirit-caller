#include "../game/ov002_duel.h"
#include "../game/ov002_leave_field.h"

struct S0220a9b4 { u16 f0; u16 bit0:1; u16 a:13; u16 bit14:1; u16 rest:1; };

int Ov002_CanActivateRockBombardment(struct S0220a9b4 *self) {
    if (Ov002_GoesToGraveByOwnerAndKind(self->bit0, 1) != 0) {
        return gOv002_Duel.players[(self->bit0 ^ self->bit14) & 1].deckCount != 0;
    }
    return 0;
}
