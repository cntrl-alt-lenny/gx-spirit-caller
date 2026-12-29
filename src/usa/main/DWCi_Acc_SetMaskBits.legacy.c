/* DWCi_Acc_SetMaskBits: validated bitfield insert — reject if a1 has bits outside the
 * a3 mask; else *a0 = (*a0 & ~(a3<<a2)) | (a1<<a2); return 1. Legacy 1.2/sp2p3. */
#include "../game/dwc_account.h"

int DWCi_Acc_SetMaskBits(int *word, int value, int shift, int mask) {
    if (value & ~mask) {
        return 0;
    }
    *word = (*word & ~(mask << shift)) | (value << shift);
    return 1;
}
