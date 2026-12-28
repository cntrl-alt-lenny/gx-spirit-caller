#include <nitro/wcm.h>
#include "../game/library_objects.h"
#include "../game/wireless_library.h"

#define MAX_AID 2007            /* the highest number an 802.11 access point gives */

extern WcmWork *gWcmWork;
extern void WcmWmcbStartDCF(WmEvent *event);
/* `line` grows with the place of the call: a line number of the original file (guess). */
extern void WcmNotify(int result, int bssDesc, int detail, int line);
extern int WM_StartDCF(int callback, void *buffer, unsigned int size);

/* The callback of WM_StartConnectEx, also called when the connection ends. Once connected it starts
 * the data transfer; a refused connection ends in a reset, which reports it. */
void WcmWmcbConnect(WmEvent *event) {
    switch (event->connect.error) {
    case WM_ERRCODE_SUCCESS:
        switch ((int)event->connect.state) {
        case WM_STATECODE_BEACON_LOST:
        case WM_STATECODE_DISCONNECTED:
            switch (gWcmWork->phase) {
            case WCM_PHASE_DISCONNECTING:
                gWcmWork->aid = 0;
                /* fall through */
            case WCM_PHASE_CONNECTING:
                WcmSetPhase(WCM_PHASE_ERROR);
                return;
            case WCM_PHASE_CONNECTED:
                gWcmWork->aid = 0;
                gWcmWork->notifyId = WCM_NOTICE_DISCONNECT;
                /* fall through */
            case WCM_PHASE_ERROR:
                WcmWmReset();
                return;
            default:
                break;
            }
            break;
        case WM_STATECODE_CONNECTED:
            if (gWcmWork->phase == WCM_PHASE_ERROR) {
                WcmSetPhase(WCM_PHASE_CONNECTING);
                WcmWmReset();
                return;
            }
            if (event->connect.aid >= 1 && event->connect.aid <= MAX_AID) {
                gWcmWork->aid = event->connect.aid;
                switch (WM_StartDCF((int)WcmWmcbStartDCF, gWcmWork->recvBuffer,
                    sizeof(gWcmWork->recvBuffer))) {
                case WM_ERRCODE_OPERATING:
                    return;
                case WM_ERRCODE_FIFO_ERROR:
                    WcmSetPhase(WCM_PHASE_ERROR);
                    WcmNotify(WCM_RESULT_FAILED, (int)gWcmWork->bssDesc, 0, 2029);
                    return;
                case WM_ERRCODE_ILLEGAL_STATE:
                default:
                    WcmSetPhase(WCM_PHASE_FATAL);
                    WcmNotify(WCM_RESULT_FATAL, (int)gWcmWork->bssDesc, 0, 2038);
                    return;
                }
            }
            WcmWmReset();
            return;
        case WM_STATECODE_CONNECT_START:
        case WM_STATECODE_DISCONNECTED_FROM_MYSELF:
            break;
        case WM_STATECODE_PARENT_START:
        default:
            WcmSetPhase(WCM_PHASE_FATAL);
            WcmNotify(WCM_RESULT_FATAL, (int)gWcmWork->bssDesc, event->connect.state, 2052);
            return;
        }
        break;
    case WM_ERRCODE_FAILED:
        gWcmWork->connectResult = event->connect.statusCode;
        /* fall through */
    case WM_ERRCODE_INVALID_PARAM:
    case 11:
    case 12:
        WcmSetPhase(WCM_PHASE_CONNECTING);
        WcmWmReset();
        return;
    case WM_ERRCODE_OPERATING:
    case WM_ERRCODE_ILLEGAL_STATE:
    case WM_ERRCODE_WM_DISABLE:
    case WM_ERRCODE_NO_DATASET:
    case WM_ERRCODE_NO_CHILD:
    case WM_ERRCODE_FIFO_ERROR:
    case WM_ERRCODE_TIMEOUT:
    case WM_ERRCODE_SEND_QUEUE_FULL:
    default:
        WcmSetPhase(WCM_PHASE_FATAL);
        WcmNotify(WCM_RESULT_FATAL, (int)gWcmWork->bssDesc, 0, 2075);
        break;
    }
}
