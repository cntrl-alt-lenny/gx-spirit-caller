/* Puts `value` into the bits `mask << shift` of the word. Returns 0 and changes nothing if the
 * value does not fit. */
#include "game/dwc_account.h"

int DWCi_Acc_SetMaskBits(int *word, int value, int shift, int mask) {
    if (value & ~mask) {
        return 0;
    }
    *word = (*word & ~(mask << shift)) | (value << shift);
    return 1;
}
