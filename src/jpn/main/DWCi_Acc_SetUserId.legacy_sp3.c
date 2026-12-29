/* DWCi_Acc_SetUserId: store a 43-bit id in the node. The high 11 bits go into the
 * low field of the flag word, the low 32 bits into the second word.
 * Counterpart of the getter DWCi_Acc_GetUserId. */
#include "game/dwc_record.h"
#include "../game/dwc_account.h"

void DWCi_Acc_SetUserId(DwcRecord *node, unsigned long long id) {
    DWCi_Acc_SetMaskBits((int *)&node->flags, (int)(id >> 32), 0, 0x7ff);
    node->low = (int)id;
}
