#include "ov004_wifi.h"

extern const u8 data_ov004_022096b0[];
extern const u8 data_ov004_022096b8[];
extern void func_020927e4(void *addr, unsigned int size);

void func_ov004_021f9898(ScanCallback *results) {
    BssDesc *desc;
    int i, j;
    UsbAp *point;
    UsbApSearch *ctx;

    for (i = 0; i < results->bssCount; i++) {
        desc = results->bss[i];
        func_020927e4(desc, sizeof(BssDesc));
        if (func_020a734c(desc->ssid, data_ov004_022096b8, 8) != 0) {
            continue;
        }

        j = 0;
        point = data_ov004_022939e0->aps;
        ctx = data_ov004_022939e0;
        /* A plainer loop without ctx and point compiled to longer code. */
        for (;;) {
            if (func_020a734c(desc->bssid, point->mac, 6) == 0) {
                if (ctx->aps[j].registered == 0 && (desc->ssid[9] & 1)) {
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
                if (func_020a734c(ctx->aps[j].mac, data_ov004_022096b0, 6) == 0) {
                    func_02094688(desc->bssid, ctx->aps[j].mac, 6);
                    data_ov004_022939e0->aps[j].registered = (desc->ssid[9] & 1) ? 1 : 0;
                    break;
                }
            }
            break;
        }
    }
}
