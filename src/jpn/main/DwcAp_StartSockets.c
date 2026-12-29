#include "../game/dwc_session.h"

extern void *DwcAp_GetWorkBlock(int sel);
extern void DwcAp_BuildSocketSettings(DwcApContext *context, DwcApWork *work,
                                      DwcApSocketSettings *out);
extern int SOC_Startup(DwcApSocketSettings *settings);
extern void DwcAp_RecordError(int error);

extern int gSoclPollSleepTime;

/* State 10: starts the sockets. Returns 12, or 17 when that failed. */
int DwcAp_StartSockets(DwcApWork *work) {
    DwcApContext *context = DwcAp_GetWorkBlock(1);
    DwcApSocketSettings *settings = DwcAp_GetWorkBlock(4);

    DwcAp_BuildSocketSettings(context, work, settings);
    gSoclPollSleepTime = 4;

    if (SOC_Startup(settings) == 0) {
        return 12;
    }

    DwcAp_RecordError(2);
    return 17;
}
