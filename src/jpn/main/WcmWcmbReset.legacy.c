#include <nitro/wcm.h>
#include "game/library_objects.h"
#include "../game/wireless_library.h"

/* An 802.11 status code: the access point asks for data rates that we did not offer. */
#define STATUS_RATES_NOT_SUPPORTED 18
#define RETRY_RATE_BITS 0x24    /* the supportedRates bits added for the second try */

#define UNK10000 (WCM_OPTION_SET_UNK10000 | WCM_OPTION_UNK10000)
#define UNK40000 (WCM_OPTION_SET_UNK40000 | WCM_OPTION_UNK40000)

extern WcmWork *gWcmWork;
extern void WcmWmcbConnect(WmEvent *event);
extern void WcmWmcbCommon(WmEvent *event);
/* `line` grows with the place of the call: a line number of the original file (guess). */
extern void WcmNotify(int result, int bssDesc, int detail, int line);
extern int WM_PowerOff(int callback);

/* WM_Reset has ended. Reports the end of what ran before it and goes back to the idle phase, or on
 * with WCM_TerminateAsync. A connection refused for its rates is tried once more with more of
 * them. */
void WcmWcmbReset(WmEvent *event) {
    int result;
    unsigned short status;

    if (event->head.error == WM_ERRCODE_SUCCESS) {
        gWcmWork->resetting = 0;
        gWcmWork->aid = 0;
        switch (gWcmWork->phase) {
        case WCM_PHASE_SEARCH_STARTING:
        case WCM_PHASE_SEARCHING:
            WcmSetPhase(WCM_PHASE_IDLE);
            WcmNotify(WCM_RESULT_FAILED, 0, 0, 2293);
            return;
        case WCM_PHASE_SEARCH_ENDING:
            WcmSetPhase(WCM_PHASE_IDLE);
            WcmNotify(WCM_RESULT_OK, 0, 0, 2299);
            return;
        case WCM_PHASE_CONNECTING:
            status = gWcmWork->connectResult;
            gWcmWork->connectResult = 0;
            if (status == STATUS_RATES_NOT_SUPPORTED &&
                (gWcmWork->bss.supportedRates & RETRY_RATE_BITS) != RETRY_RATE_BITS) {
                unsigned short unk40000;
                int notUnk10000;

                gWcmWork->bss.supportedRates |= RETRY_RATE_BITS;
                unk40000 = (gWcmWork->option & UNK40000) == UNK40000 ? 1 : 0;
                notUnk10000 = (gWcmWork->option & UNK10000) == UNK10000 ? 0 : 1;
                result = WM_StartConnectEx((int)WcmWmcbConnect,
                    (unsigned short *)gWcmWork->bssDesc, 0, notUnk10000, unk40000);
                switch (result) {
                case WM_ERRCODE_OPERATING:
                    return;
                case WM_ERRCODE_FIFO_ERROR:
                    WcmSetPhase(WCM_PHASE_ERROR);
                    WcmNotify(WCM_RESULT_FAILED, (int)gWcmWork->bssDesc, status, 2332);
                    return;
                case WM_ERRCODE_ILLEGAL_STATE:
                default:
                    WcmSetPhase(WCM_PHASE_FATAL);
                    WcmNotify(WCM_RESULT_FATAL, (int)gWcmWork->bssDesc, status, 2341);
                    return;
                }
            }
            WcmSetPhase(WCM_PHASE_IDLE);
            WcmNotify(WCM_RESULT_FAILED, (int)gWcmWork->bssDesc, status, 2349);
            return;
        case WCM_PHASE_CONNECTED:
        case WCM_PHASE_ERROR:
            WcmSetPhase(WCM_PHASE_IDLE);
            WcmNotify(WCM_RESULT_OK, (int)gWcmWork->bssDesc, 1, 2357);
            return;
        case WCM_PHASE_DISCONNECTING:
            WcmSetPhase(WCM_PHASE_IDLE);
            WcmNotify(WCM_RESULT_OK, (int)gWcmWork->bssDesc, 0, 2364);
            return;
        case WCM_PHASE_TERMINATING:
            result = WM_PowerOff((int)WcmWmcbCommon);
            switch (result) {
            case WM_ERRCODE_OPERATING:
                return;
            case WM_ERRCODE_FIFO_ERROR:
                WcmSetPhase(WCM_PHASE_ERROR);
                WcmNotify(WCM_RESULT_FAILED, 0, 0, 2378);
                return;
            case WM_ERRCODE_ILLEGAL_STATE:
            default:
                WcmSetPhase(WCM_PHASE_FATAL);
                WcmNotify(WCM_RESULT_FATAL, 0, 0, 2387);
                return;
            }
        default:
            WcmSetPhase(WCM_PHASE_FATAL);
            WcmNotify(WCM_RESULT_FATAL, 0, gWcmWork->phase, 2393);
            return;
        }
    }
    WcmSetPhase(WCM_PHASE_FATAL);
    WcmNotify(WCM_RESULT_FATAL, 0, 0, 2400);
}
