#pragma thumb on
#include "ov004_aoss.h"

/* The network joined, as a list. */
void Ov004_FillAossJoinedList(AossScanList *out, ClientNetwork *desc, int joined) {
    out->count = joined;
    Ov004_FillAossScanEntry(desc, out->entries);
}
