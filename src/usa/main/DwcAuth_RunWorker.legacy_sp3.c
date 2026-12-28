#include <nitro/types.h>
#include <nitro/os_sync.h>
#include <nitro/os_time.h>
#include "../game/dwc_http.h"

extern void DwcAuth_SetStatus(int status);
extern int DwcAuth_ProcessReply(void);
extern void OS_Sleep(unsigned int delay);
extern unsigned long long _ll_udiv(unsigned long long a, unsigned long long b);

/* The login's thread: waits for each request and either ends with a status or, 5 seconds later,
 * sends the request again. */
void DwcAuth_RunWorker(void) {
    int retries = 0;
    int readWifiInfo;
    int status;
    unsigned long long start;

    for (;;) {
        if (gDwcAuthWork->http->thread.id != 0) {
            OS_JoinThread(&gDwcAuthWork->http->thread);
        }
        status = gDwcAuthWork->http->result;
        if (status != DWC_HTTP_DONE) {
            gDwcAuthWork->result.code = DWC_AUTH_CODE_ERROR;
            status = gDwcAuthWork->http->result;
            if (status == DWC_HTTP_STOPPED) {
                DwcAuth_SetStatus(DWC_AUTH_STOPPED);
                return;
            }
            if (retries > 2) {
                if (status == DWC_HTTP_ERROR_RESOLVE) {
                    DwcAuth_SetStatus(DWC_AUTH_ERROR_RESOLVE);
                    return;
                }
                if (status == DWC_HTTP_ERROR_CONNECT) {
                    DwcAuth_SetStatus(DWC_AUTH_ERROR_CONNECT);
                    return;
                }
                DwcAuth_SetStatus(13);
                return;
            }
            ++retries;
            readWifiInfo = 1;
        } else {
            status = DwcAuth_ProcessReply();
            switch (status) {
            case DWC_AUTH_DONE:
                DwcAuth_SetStatus(DWC_AUTH_DONE);
                return;
            case 16:
                if (retries > 2) {
                    DwcAuth_SetStatus(16);
                    return;
                }
                ++retries;
                readWifiInfo = 0;
                break;
            case 17:
                DwcAuth_SetStatus(status);
                return;
            default:
                if (retries >= 2) {
                    DwcAuth_SetStatus(status);
                    return;
                }
                ++retries;
                readWifiInfo = 1;
                break;
            }
        }
        start = OS_GetTick();
        while (_ll_udiv((OS_GetTick() - start) << 6, 33514) < 5000) {
            OS_LockMutex(&gDwcAuthWork->mutex);
            if (gDwcAuthWork->stop == 1) {
                gDwcAuthWork->result.code = DWC_AUTH_CODE_ERROR;
                OS_UnlockMutex(&gDwcAuthWork->mutex);
                DwcAuth_SetStatus(DWC_AUTH_STOPPED);
                return;
            }
            OS_UnlockMutex(&gDwcAuthWork->mutex);
            OS_Sleep(5000);
        }
        DwcHttp_CleanupRequest(gDwcAuthWork->http);
        OS_LockMutex(&gDwcAuthWork->mutex);
        gDwcAuthWork->status = DwcAuth_SendRequest(readWifiInfo);
        if (gDwcAuthWork->status != 0) {
            gDwcAuthWork->result.code = DWC_AUTH_CODE_ERROR;
            OS_UnlockMutex(&gDwcAuthWork->mutex);
            return;
        }
        OS_UnlockMutex(&gDwcAuthWork->mutex);
    }
}
