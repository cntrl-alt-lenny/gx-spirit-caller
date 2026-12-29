#include "game/dwc_record.h"

unsigned long long DWCi_Acc_GetUserId(volatile DwcRecord *p) {
    unsigned int hi = p->flags & 0x7ff;
    unsigned int lo = p->low;
    return ((unsigned long long)hi << 32) | lo;
}
