#include "ov004_wifi.h"
#include <nitro/os_cache.h>

extern const u8 gOv004_NoUsbConnectorMac[];
extern const u8 gOv004_UsbConnectorName[];

void Ov004_CollectUsbConnectors(ScanResults *results) {
    ScannedNetwork *desc;
    int i, j;
    UsbAp *point;
    UsbApSearch *ctx;

    for (i = 0; i < results->networkCount; i++) {
        desc = results->networks[i];
        DC_InvalidateRange(desc, sizeof(ScannedNetwork));
        if (memcmp(desc->networkName, gOv004_UsbConnectorName, 8) != 0) {
            continue;
        }

        j = 0;
        point = gOv004_UsbSearch->aps;
        ctx = gOv004_UsbSearch;
        /* A plainer loop without ctx and point compiled to longer code. */
        for (;;) {
            if (memcmp(desc->address, point->mac, 6) == 0) {
                if (ctx->aps[j].registered == 0 && (desc->networkName[9] & 1)) {
                    if (ctx->callback != 0) {
                        ctx->callback(1);
                    }
                    return;
                }
                break;
            }
            point++;
            if (++j < 16) {
                continue;
            }
            for (j = 0; j < 16; j++) {
                if (memcmp(ctx->aps[j].mac, gOv004_NoUsbConnectorMac, 6) == 0) {
                    MI_CpuCopyBytes(desc->address, ctx->aps[j].mac, 6);
                    gOv004_UsbSearch->aps[j].registered = (desc->networkName[9] & 1) ? 1 : 0;
                    break;
                }
            }
            break;
        }
    }
}
