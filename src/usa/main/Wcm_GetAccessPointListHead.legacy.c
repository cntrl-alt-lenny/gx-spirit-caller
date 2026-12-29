/* Returns the oldest entry of the access point list: WcmAppendApList adds at the
 * tail, and this reads the head.
 * Wcm_GetAccessPointListHead: guarded accessor -> returns list head (f2270->f4) when
 * f2270!=0 && count>0xc, else 0. Style A epilogue with sub-sp, single
 * push {lr} only (no callee regs needed; WCMi_GetSystemWork is the only call,
 * base stays caller-saved) -> `.legacy.c` (mwcc 1.2/sp2p3). */

#include "../game/wireless_scan.h"
#include <nitro/wcm.h>

#include "../game/library_objects.h"

void *Wcm_GetAccessPointListHead(void) {
    WcmWork *work = WCMi_GetSystemWork();
    WcmApList *list = work->apList;
    if (list != 0 && work->apListSize > sizeof(WcmApList)) {
        return list->head;
    }
    return 0;
}
