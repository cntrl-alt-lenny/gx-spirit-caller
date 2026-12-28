#include <nitro/os_cache.h>
#include <nitro/wcm.h>
#include "../game/library_objects.h"
#include "../game/wireless_library.h"

extern WcmWork *gWcmWork;
/* `line` grows with the place of the call: a line number of the original file (guess). */
extern void WcmNotify(int result, int bssDesc, int detail, int line);
extern void WCMi_CpsifRecvCallback(char *payload);
extern void WCMi_ShelterRssi(int sample);

/* The callback of WM_StartDCF: the transfer has begun, which completes the connection, or a frame
 * has arrived. The high byte at 0x0e of a frame is an encoded signal sample; WCMi_ShelterRssi
 * decodes it. */
void WcmWmcbStartDCF(WmEvent *event) {
    switch (event->packet.error) {
    case WM_ERRCODE_SUCCESS:
        switch (event->packet.state) {
        case WM_STATECODE_DCF_START:
            if (gWcmWork->phase == WCM_PHASE_ERROR) {
                WcmSetPhase(WCM_PHASE_CONNECTING);
                WcmWmReset();
            } else {
                WcmSetPhase(WCM_PHASE_CONNECTED);
                WcmNotify(WCM_RESULT_OK, (int)gWcmWork->bssDesc, 0, 2162);
            }
            return;
        case WM_STATECODE_DCF_IND:
            WCMi_ShelterRssi((*(unsigned short *)((char *)event->packet.received + 0xe) >> 8) &
                0xff);
            DC_InvalidateRange(event->packet.received, sizeof(gWcmWork->recvBuffer));
            WCMi_CpsifRecvCallback(event->packet.received);
            return;
        default:
            WcmSetPhase(WCM_PHASE_FATAL);
            WcmNotify(WCM_RESULT_FATAL, (int)gWcmWork->bssDesc, event->packet.state, 2177);
            return;
        }
    case WM_ERRCODE_WM_DISABLE:
    default:
        WcmSetPhase(WCM_PHASE_FATAL);
        WcmNotify(WCM_RESULT_FATAL, (int)gWcmWork->bssDesc, 0, 2188);
        return;
    }
}
