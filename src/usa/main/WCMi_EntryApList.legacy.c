#include <nitro/mi.h>
#include <nitro/wcm.h>
#include "../game/library_objects.h"

extern WcmApEntry *WcmSearchApList(unsigned char *addr);
extern WcmApEntry *WcmAllocApList(void);
extern void *Wcm_GetAccessPointListHead(void);
extern void WcmAppendApList(WcmApEntry *entry);

/* Refresh an existing access point or take a new entry. Mode 1 can reuse the oldest. */
void WCMi_EntryApList(char *bssDesc, int scanValue) {
    WcmBssDesc *network = (WcmBssDesc *)bssDesc;
    WcmWork *work;
    WcmApEntry *entry;

    work = WCMi_GetSystemWork();
    if (work == 0) {
        return;
    }
    if (work->apListLocked != 0) {
        return;
    }
    if (network->gameInfoLength != 0) {
        return;
    }
    entry = WcmSearchApList(network->bssid);
    if (entry == 0) {
        entry = WcmAllocApList();
    }
    if (entry == 0) {
        if (work->apListMode == 1) {
            entry = Wcm_GetAccessPointListHead();
        }
    }
    if (entry == 0) {
        return;
    }
    entry->scanValue = (unsigned short)scanValue;
    MIi_CpuCopyFast(bssDesc, entry->bssDesc, WCM_BSS_DESC_SIZE);
    WcmAppendApList(entry);
}
