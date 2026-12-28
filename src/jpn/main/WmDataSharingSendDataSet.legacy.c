/* WmDataSharingSendDataSet: on the parent, sends the set being filled if nobody's data is missing,
 * and prepares another one. */
#include "../game/wireless_library.h"
#include <nitro/mi.h>
#include <nitro/os_irq.h>

typedef unsigned short u16;

/* `leaveOut` 1: the set goes out without bit 0 (the parent) in its aids. */
void WmDataSharingSendDataSet(WmDataSharing *sharing, int leaveOut) {
    int irq = OS_DisableIrq();

    if (sharing->sets[sharing->fillIndex].aids == 0) {
        u16 full;
        int ready = WMi_GetMPReadyAIDs();

        full = sharing->fillIndex;
        u16 next = WM_NEXT_SHARED_SET(full);
        u16 cleared;
        int result;

        if (sharing->isDouble == 1) {
            cleared = WM_NEXT_SHARED_SET(next);
        } else {
            cleared = next;
        }
        MIi_CpuClear16(0, &sharing->sets[cleared], sizeof(WmSharedSet));
        sharing->sets[cleared].aids = sharing->aids & (ready | 1);
        sharing->fillIndex = next;
        sharing->sets[full].aids = sharing->aids;
        if (leaveOut == 1) {
            sharing->sets[full].aids &= ~1;
        }
        OS_RestoreIrq(irq);
        result = WM_SetMPDataToPortEx(WmDataSharingSetDataCallback, sharing, &sharing->sets[full],
            sharing->setSize, (u16)(sharing->aids & ready), sharing->port, 1);
        if (result == WM_ERRCODE_NO_CHILD) {
            sharing->sequences[full] = WM_NO_SEQUENCE;
            sharing->sentIndex = WM_NEXT_SHARED_SET(sharing->sentIndex);
        } else if (result == WM_ERRCODE_SUCCESS) {
            return;
        } else if (result != WM_ERRCODE_OPERATING) {
            sharing->status = WM_SHARING_FAILED;
        }
    } else {
        OS_RestoreIrq(irq);
    }
}
