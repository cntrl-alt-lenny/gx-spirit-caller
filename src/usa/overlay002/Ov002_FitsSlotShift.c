#include "ov002_core.h"

extern char gOv002_Battle[];
extern int Ov002_CanAttackMonster(int a, int b, int player, int idx, int mode);

int Ov002_FitsSlotShift(struct Ov002Self *self, int player, int idx) {
    if (idx >= 5) {
        return 0;
    }
    if (self->b0 != player) {
        return 0;
    }
    if (func_ov002_021c1e10(self, player, idx) == 0) {
        return 0;
    }
    if (*(int *)(gOv002_Battle + 0x4) == player &&
        *(int *)(gOv002_Battle + 0x20) == idx) {
        return 0;
    }
    return Ov002_CanAttackMonster(*(int *)(gOv002_Battle + 0x0),
                                *(int *)(gOv002_Battle + 0x1c),
                                player, idx, 0);
}
