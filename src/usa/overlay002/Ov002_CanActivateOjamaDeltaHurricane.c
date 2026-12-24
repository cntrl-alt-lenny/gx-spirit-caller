#include "ov002_core.h"

extern int Ov002_CountFaceUpCardsOf(int player, int id);

int Ov002_CanActivateOjamaDeltaHurricane(struct Ov002Self *self) {
    struct Cmd { u16 f0; u16 pad0 : 6; u16 cmd : 6; u16 pad1 : 4; };
    if (((struct Cmd *)self)->cmd != 0x23) {
        if (Ov002_CountFaceUpCardsOf(self->b0, 0x1681) == 0) return 0;
        if (Ov002_CountFaceUpCardsOf(self->b0, 0x16b3) == 0) return 0;
        if (Ov002_CountFaceUpCardsOf(self->b0, 0x16b4) == 0) return 0;
    }
    return 1;
}
