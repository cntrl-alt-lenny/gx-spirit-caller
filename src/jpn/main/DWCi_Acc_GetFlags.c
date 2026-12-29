/* DWCi_Acc_GetFlags: extract bits [31:11] of `*p` (`(*p >> 11) & 0x1fffff`). */

#include "../game/dwc_account.h"

unsigned int DWCi_Acc_GetFlags(const void *record) {
    const unsigned int *p = record;

    return (*p >> 11) & 0x1fffff;
}
