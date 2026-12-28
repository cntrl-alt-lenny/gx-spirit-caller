#include <nitro/wcm.h>
#include <nitro/wm_state.h>
#include "game/library_objects.h"
#include "../game/wireless_library.h"

/* no WM_ERRCODE_: stays when the command has no next step here, which ends in FATAL */
#define NO_RESULT 20

#define UNK10000 (WCM_OPTION_SET_UNK10000 | WCM_OPTION_UNK10000)
#define UNK40000 (WCM_OPTION_SET_UNK40000 | WCM_OPTION_UNK40000)

/* The network of a failed connection, NULL for another request. The original reads notifyId as a
 * signed number here. */
#define FAILED_BSS_DESC \
    (*(short *)&gWcmWork->notifyId == WCM_NOTICE_CONNECT ? (int)gWcmWork->bssDesc : 0)

extern WcmWork *gWcmWork;
extern void WcmWmcbConnect(WmEvent *event);
/* `line` grows with the place of the call: a line number of the original file (guess). */
extern void WcmNotify(int result, int bssDesc, int detail, int line);
extern int WM_PowerOn(int callback);
extern int WM_Disable(int callback);
extern int WM_SetWEPKeyEx(int callback, int mode, int keyId, int key);

/* One step of a request has ended; starts the next. Startup: enable, power on. Cleanup and
 * termination: power off, disable. Connection: life time, beacon indication, WEP key, connect. */
void WcmWmcbCommon(WmEvent *event) {
    int result = NO_RESULT;

    switch (event->head.error) {
    case WM_ERRCODE_SUCCESS:
        switch ((int)event->head.command) {
        case WM_COMMAND_ENABLE:
            result = WM_PowerOn((int)WcmWmcbCommon);
            break;
        case WM_COMMAND_DISABLE:
            switch (WM_Finish()) {
            case WM_ERRCODE_SUCCESS:
                WcmSetPhase(WCM_PHASE_INITIALIZED);
                WcmNotify(WCM_RESULT_OK, 0, 0, 1635);
                return;
            case WM_ERRCODE_WM_DISABLE:
            default:
                WcmSetPhase(WCM_PHASE_FATAL);
                WcmNotify(WCM_RESULT_FATAL, 0, 0, 1644);
                return;
            }
        case WM_COMMAND_POWER_ON:
            WcmSetPhase(WCM_PHASE_IDLE);
            WcmNotify(WCM_RESULT_OK, 0, 0, 1651);
            return;
        case WM_COMMAND_POWER_OFF:
            result = WM_Disable((int)WcmWmcbCommon);
            break;
        case WM_COMMAND_SET_LIFE_TIME:
            result = WM_SetBeaconIndication((int)WcmWmcbCommon, 0);
            break;
        case WM_COMMAND_SET_BEACON_INDICATION:
            result = WM_SetWEPKeyEx((int)WcmWmcbCommon, gWcmWork->wepMode, gWcmWork->wepKeyId,
                (int)gWcmWork->wepKey);
            break;
        case WM_COMMAND_SET_WEP_KEY_EX: {
            int notUnk10000;
            unsigned short unk40000 = (gWcmWork->option & UNK40000) == UNK40000 ? 1 : 0;

            if ((gWcmWork->option & UNK10000) == UNK10000) {
                notUnk10000 = 0;
            } else {
                notUnk10000 = 1;
            }
            result = WM_StartConnectEx((int)WcmWmcbConnect, (unsigned short *)gWcmWork->bssDesc,
                0, notUnk10000, unk40000);
            break;
        }
        }
        switch (result) {
        case WM_ERRCODE_OPERATING:
            return;
        case WM_ERRCODE_FIFO_ERROR:
            WcmSetPhase(WCM_PHASE_ERROR);
            WcmNotify(WCM_RESULT_FAILED, FAILED_BSS_DESC, 0, 1711);
            return;
        case WM_ERRCODE_ILLEGAL_STATE:
        default:
            WcmSetPhase(WCM_PHASE_FATAL);
            WcmNotify(WCM_RESULT_FATAL, FAILED_BSS_DESC, 0, 1720);
            return;
        }
    case WM_ERRCODE_FAILED:
        WcmSetPhase(WCM_PHASE_ERROR);
        WcmNotify(WCM_RESULT_FAILED, FAILED_BSS_DESC, 0, 1758);
        return;
    case WM_ERRCODE_OPERATING:
    case WM_ERRCODE_ILLEGAL_STATE:
    case WM_ERRCODE_WM_DISABLE:
    default:
        WcmSetPhase(WCM_PHASE_FATAL);
        WcmNotify(WCM_RESULT_FATAL, FAILED_BSS_DESC, 0, 1768);
        return;
    }
}
