/* DwcAp_StepSearch: legacy_sp3 tier (1.2/sp4). Cascades through several
 * (b,c)/result checks, tail-calling one of several handlers.
 */
#include <nitro/wcm.h>
#include "../game/dwc_session.h"

extern void *DwcAp_GetWorkBlock(int sel);
extern unsigned int DwcAp_GetState(void);
extern int DwcAp_StartFirstSearch(DwcApWork *work);
extern int DwcAp_SelectCandidate(DwcApWork *work, int state);
extern int DwcAp_SearchNextChannel(DwcApWork *work);
extern int DwcAp_RunFoundApSearch(DwcApWork *work);
extern int DwcAp_UpdateSlotSearch(DwcApWork *work);

int DwcAp_StepSearch(void) {
    DwcApWork *a = DwcAp_GetWorkBlock(0x10);
    int b = DwcAp_GetState();
    int c = WCM_GetPhase();
    int r;

    if (b == 2 && c == 3) {
        r = DwcAp_StartFirstSearch(a);
        goto end;
    }
    if (b == 6) {
        r = DwcAp_SelectCandidate(a, b);
        goto end;
    }
    if (c != 3 && c != 6) {
        r = b;
        goto end;
    }
    r = DwcAp_SelectCandidate(a, b);
    if (r == 7) {
        goto end;
    }
    if (r == 3) {
        r = DwcAp_SearchNextChannel(a);
        goto end;
    }
    if (r == 4) {
        r = DwcAp_RunFoundApSearch(a);
        goto end;
    }
    if (r == 5) {
        r = DwcAp_UpdateSlotSearch(a);
    }
end:
    return r;
}
