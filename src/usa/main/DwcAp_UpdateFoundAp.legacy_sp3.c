#include "../game/dwc_ap_scan.h"
#include <nitro/mi.h>

#include "../game/dwc_session.h"

static inline int GetLevel_0203cfa8(int info) {
    unsigned char level;

    if (info & 2) {
        level = info >> 2;
    } else {
        level = (info >> 2) + 0x19;
    }
    return level;
}

void DwcAp_UpdateFoundAp(int idx, DwcApFound *rec, int flag, DwcApWork *g) {
    DwcApFound *e = &g->found[idx];
    DwcApFoundState *p = &g->foundState[idx];
    unsigned char level = GetLevel_0203cfa8(rec->info);

    if (level > p->level) {
        p->level = level;
        p->flags = (p->flags & ~0x7f) | (flag & 0x7f);
    }
    Copy32(rec, e, sizeof(DwcApFound));
}
