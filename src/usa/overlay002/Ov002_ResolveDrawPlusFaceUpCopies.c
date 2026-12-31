#include "../game/ov002_chain_state.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_piles.h"

int Ov002_ResolveDrawPlusFaceUpCopies(Ov002Effect *self) {
    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        Ov002_QueueEffectDraw(self->player, 1);
        gOv002_Chain.resolveValue = Ov002_CountFaceUpSlotMatches(self->player, 0x181e);
        return 0x7f;
    case 0x7f:
        if (gOv002_Chain.resolveValue == 0) {
            return 0;
        }
        Ov002_QueueEffectDraw(self->player, 1);
        gOv002_Chain.resolveValue--;
        return 0x7f;
    default:
        return 0;
    }
}
