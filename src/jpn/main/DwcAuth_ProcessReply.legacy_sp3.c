#include <nitro/types.h>
#include "../game/dwc_http.h"

extern char gDwcAuthWorkAllocName[];        /* the names given to alloc */
extern char gDwcAuthWorkFreeName[];        /* and free */
extern int DwcAuth_ParseReply(void);
extern int DwcAuth_SaveWiFiId(DwcWifiInfo *info, void *work);
extern int DWCi_AUTH_MakeWiFiID(void *work);
struct DwcConsoleId;
extern int DwcAuth_MakeRandomWiFiInfo(struct DwcConsoleId *info);

#define ALIGN32(p) ((void *)(((unsigned int)(p) + 0x1f) & ~0x1f))

/* Acts on a finished request. Codes 20002 and 20108 write the Wi-Fi record saved in the console;
 * 20104 only makes new values in gDwcAuthWifiInfo.
 * Returns DWC_AUTH_DONE or the status that DwcAuth_RunWorker is to judge. */
int DwcAuth_ProcessReply(void) {
    DwcHttpAllocFunc alloc = gDwcAuthWork->config.alloc;
    DwcHttpFreeFunc release = gDwcAuthWork->config.free;
    void *work;
    int code;

    if (DwcHttp_ParseResponse(gDwcAuthWork->http, 0) != 1) {
        gDwcAuthWork->result.code = DWC_AUTH_CODE_ERROR;
        return 14;
    }
    if (DwcAuth_ParseReply() != 0) {
        return 14;
    }
    code = gDwcAuthWork->result.code;
    if (code < DWC_AUTH_CODE_ERROR) {
        if (code == 20002) {
            work = alloc(gDwcAuthWorkAllocName, 0x71f);
            if (work == 0) {
                gDwcAuthWork->result.code = DWC_AUTH_CODE_ERROR;
                return DWC_AUTH_ERROR_MEMORY;
            }
            if (DwcAuth_SaveWiFiId(&gDwcAuthWifiInfo, ALIGN32(work)) != 1) {
                release(gDwcAuthWorkFreeName, work, 0);
                gDwcAuthWork->result.code = DWC_AUTH_CODE_ERROR;
                return 15;
            }
            release(gDwcAuthWorkFreeName, work, 0);
        }
        return DWC_AUTH_DONE;
    }
    switch (code) {
    case 20104:
        DwcAuth_MakeRandomWiFiInfo(&gDwcAuthWifiInfo);
        gDwcAuthWork->result.code = 20104;
        return 16;
    case 20108:
        work = alloc(gDwcAuthWorkAllocName, 0x700);
        if (work == 0) {
            gDwcAuthWork->result.code = 20108;
            return 17;
        }
        DWCi_AUTH_MakeWiFiID(ALIGN32(work));
        release(gDwcAuthWorkFreeName, work, 0);
        gDwcAuthWork->result.code = 20108;
        return 17;
    }
    return 18;
}
