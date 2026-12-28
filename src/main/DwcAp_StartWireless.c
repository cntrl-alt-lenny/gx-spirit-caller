/* DwcAp_StartWireless: if WCM_GetPhase()'s state isn't 1, bail returning 1.
 * Otherwise build a 4-word record from the shared scratch object's
 * d0a byte, reset the display (DwcAp_BuildScanList, my own DwcAp_BuildScanList.c),
 * and submit it via WCM_StartupAsync with DwcAp_HandleWcmNotify as callback;
 * result 1 or >=4 triggers DwcAp_RecordError(1) and returns 0x11, else 2. */
#include <nitro/wcm.h>
#include "game/library_objects.h"

extern void *DwcAp_GetWorkBlock(int sel);
extern int  DwcAp_BuildScanList(int a0);
extern int WCM_StartupAsync(const WcmConfig *config, void (*notify)(void *));
extern void DwcAp_HandleWcmNotify(void *p);
extern void DwcAp_RecordError(int a);

int DwcAp_StartWireless(void) {
    int state = WCM_GetPhase();
    void *base = DwcAp_GetWorkBlock(0x10);
    if (state == 1) {
        WcmConfig rec;
        rec.dmaNo = ((unsigned char *)base)[0xd0a];
        rec.apListBuffer = 0;
        rec.apListSize = 0;
        rec.apListMode = 0;
        DwcAp_BuildScanList(0);
        int r = WCM_StartupAsync(&rec, DwcAp_HandleWcmNotify);
        if (r == 1 || r >= 4) {
            DwcAp_RecordError(1);
            return 0x11;
        }
    } else {
        return 1;
    }
    return 2;
}
