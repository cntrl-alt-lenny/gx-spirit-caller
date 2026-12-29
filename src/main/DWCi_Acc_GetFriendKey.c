#include "game/dwc_record.h"

unsigned long long DWCi_Acc_GetFriendKey(volatile DwcRecord *p) {
    unsigned int hi = p->high;
    unsigned int lo = p->low;
    return ((unsigned long long)hi << 32) | lo;
}
