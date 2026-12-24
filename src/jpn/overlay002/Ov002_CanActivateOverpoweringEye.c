/* Ov002_CanActivateOverpoweringEye: only when the cf016c global's +0xCF8 slot is 2, report
 * 021b34bc(opponent, 0x1318) clear. */
#include "ov002_core.h"

extern char data_ov002_022d008c[];
extern int func_ov002_021b34bc(int player, int code);

int Ov002_CanActivateOverpoweringEye(struct Ov002Self *self) {
    if (*(int *)(data_ov002_022d008c + 0xCF8) != 2)
        return 0;
    return func_ov002_021b34bc(1 - self->b0, 0x1318) == 0;
}
