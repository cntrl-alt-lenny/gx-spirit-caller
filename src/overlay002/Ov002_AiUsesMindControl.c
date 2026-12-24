#include "ov002_core.h"

extern int Ov002_CountSlotMatches(int player, int code);
extern int Ov002_CountMonsters(int player);
extern int Ov002_CountInHand(int player, int code);
extern int func_ov002_02280980(int player);

int Ov002_AiUsesMindControl(struct Ov002Self *self) {
    if (Ov002_CountSlotMatches(self->b0, 0x16a0) != 0) return 1;
    if (Ov002_CountMonsters(self->b0) != 0) {
        if (Ov002_CountInHand(self->b0, 0x18ca) != 0) return 1;
        if (func_ov002_02280980(self->b0) > 0) return 1;
    }
    return 0;
}
