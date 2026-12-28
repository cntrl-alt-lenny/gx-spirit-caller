#include <nitro/os_cache.h>
#include <nitro/wcm.h>
#include "../game/library_objects.h"
#include "../game/wireless_library.h"

#define NO_RESULT 20            /* no WM_ERRCODE_ */
#define SCAN_ROUNDS (WCM_OPTION_SET_SCAN_ROUNDS | WCM_OPTION_SCAN_ROUNDS)

extern WcmWork *gWcmWork;
extern int WcmCountBits(unsigned int x);
extern unsigned int OsCountZeroBits(unsigned int bits);     /* the zeros above the highest set bit */
extern void WcmWmcbEndScan(WmEvent *self);
/* `line` grows with the place of the call: a line number of the original file (guess). */
extern void WcmNotifyEx(unsigned short id, unsigned short result, int bssDesc, int detail, int line);
extern void WcmNotify(int result, int bssDesc, int detail, int line);
extern unsigned short WcmGetNextScanChannel(int previous);
extern void WCMi_EntryApList(char *bssDesc, int scanValue);
extern int WM_EndScan(WmCallback callback);
extern long long _u32_div_f(unsigned int a, unsigned int b);    /* the remainder is the high half */

/* The scan of one channel has ended. While searching it lists and reports what was found and goes
 * on with the next wanted channel, without end. */
void WcmWmcbScanEx(WmEvent *event) {
    WmScanExEvent *scan = &event->scanEx;
    int result = NO_RESULT;
    int i;
    unsigned int scanCount;
    int channelCount;

    switch (scan->error) {
    case WM_ERRCODE_SUCCESS:
        if (gWcmWork->phase == WCM_PHASE_SEARCH_STARTING) {
            WcmSetPhase(WCM_PHASE_SEARCHING);
            WcmNotify(WCM_RESULT_OK, 0, 0, 1796);
        }
        switch (gWcmWork->phase) {
        case WCM_PHASE_SEARCHING:
            gWcmWork->notifyId = WCM_NOTICE_FOUND;
            if (scan->state == WM_STATECODE_PARENT_FOUND) {
                DC_InvalidateRange(gWcmWork->scanParam.scanBuffer,
                    gWcmWork->scanParam.scanBufferSize);
                for (i = 0; i < scan->count; i++) {
                    WCMi_EntryApList(scan->bssDescs[i], scan->scanValues[i]);
                    WcmNotifyEx(WCM_NOTICE_FOUND, WCM_RESULT_OK, (int)scan->bssDescs[i],
                        (int)scan, 1818);
                }
            }
            if ((gWcmWork->option & SCAN_ROUNDS) == SCAN_ROUNDS &&
                (channelCount = WcmCountBits(gWcmWork->option & WCM_OPTION_CHANNELS)) != 0) {
                scanCount = gWcmWork->scanCount;
                if ((int)(_u32_div_f(scanCount, channelCount) >> 32) == 0) {
                    WcmNotifyEx(WCM_NOTICE_SCAN_ROUND, WCM_RESULT_OK, scanCount, 0, 1832);
                }
            }
            /* 32 less the zeros is the channel just scanned */
            gWcmWork->scanParam.channelList = (1 << WcmGetNextScanChannel((unsigned short)(32 -
                OsCountZeroBits(scan->channelList)))) >> 1;
            DC_InvalidateRange(gWcmWork->scanParam.scanBuffer,
                gWcmWork->scanParam.scanBufferSize);
            gWcmWork->scanCount++;
            result = WM_StartScanEx(WcmWmcbScanEx, &gWcmWork->scanParam);
            break;
        case WCM_PHASE_SEARCH_ENDING:
            result = WM_EndScan(WcmWmcbEndScan);
            break;
        case WCM_PHASE_TERMINATING:
            WcmWmReset();
            return;
        }
        switch (result) {
        case WM_ERRCODE_OPERATING:
            return;
        case WM_ERRCODE_FIFO_ERROR:
            WcmSetPhase(WCM_PHASE_ERROR);
            WcmNotify(WCM_RESULT_FAILED, 0, 0, 1875);
            return;
        case WM_ERRCODE_ILLEGAL_STATE:
        default:
            WcmSetPhase(WCM_PHASE_FATAL);
            WcmNotify(WCM_RESULT_FATAL, 0, 0, 1884);
            return;
        }
    case WM_ERRCODE_FAILED:
        WcmWmReset();
        return;
    case WM_ERRCODE_OPERATING:
    case WM_ERRCODE_ILLEGAL_STATE:
    case WM_ERRCODE_WM_DISABLE:
    default:
        WcmSetPhase(WCM_PHASE_FATAL);
        WcmNotify(WCM_RESULT_FATAL, 0, 0, 1901);
        return;
    }
}
