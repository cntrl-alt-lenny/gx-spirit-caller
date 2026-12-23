#pragma thumb on
#include "ov004_aoss.h"
/* The network joined, as a list. */
void func_ov004_021de80c(AossScanList *out, WMBssDesc *desc, int joined) {
    out->count = joined;
    func_ov004_021de850(desc, out->entries);
}
