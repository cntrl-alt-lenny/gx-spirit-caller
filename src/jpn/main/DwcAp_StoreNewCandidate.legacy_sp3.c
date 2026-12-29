#include "../game/dwc_ap_scan.h"
#include <nitro/mi.h>

#include "../game/dwc_session.h"

static inline unsigned char GetLevel_0203d078(int info) {
    unsigned char level;

    if (info & 2) {
        level = info >> 2;
    } else {
        level = (info >> 2) + 0x19;
    }
    return level;
}

void DwcAp_StoreNewCandidate(unsigned char kind, DwcApFound *rec, int flag, DwcApWork *g) {
    DwcApFound *e = &g->found[10];
    DwcApFoundState *p = &g->foundState[10];
    p->kind = kind;
    p->level = GetLevel_0203d078(rec->info);
    p->flags = (p->flags & ~0x7f) | (flag & 0x7f);
    Copy32(rec, e, sizeof(DwcApFound));
}
