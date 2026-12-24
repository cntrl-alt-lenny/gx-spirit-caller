/* Ov002_AiUsesJadeInsectWhistle: post command (1 - self.player, 11, 0x12a1). Tail-call. */
#include "ov002_core.h"
extern int Ov002_SlotHasEffect(int a, int b, int c);
int Ov002_AiUsesJadeInsectWhistle(struct Ov002Self *self) {
    return Ov002_SlotHasEffect(1 - self->b0, 11, 0x12a1);
}
