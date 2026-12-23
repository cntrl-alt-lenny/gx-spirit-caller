#pragma thumb on
#include "ov004_warp.h"
/* Makes the key of the first messages. */
int func_ov004_021e1840(WarpFirstKey *key, WarpSockaddr *unused) {
    WarpMac bssid;
    WarpMac own;
    char ownText[0x20];
    char bssidText[0x20];
    __memcpy(&key->tag, &data_ov004_0220a404, sizeof(key->tag));
    __memcpy(&bssid, &data_ov004_0229261c, sizeof(bssid));
    bssid.bytes[0] &= 0xfd;
    func_ov004_021e195c(own.bytes);
    __memcpy(&data_ov004_02292614, &own, sizeof(own));
    if (func_020a7440(&bssid, &own, sizeof(own)) <= 0) {
        __memcpy(&key->high, &own, sizeof(own));
        __memcpy(&key->low, &bssid, sizeof(bssid));
    } else {
        __memcpy(&key->high, &bssid, sizeof(bssid));
        __memcpy(&key->low, &own, sizeof(own));
    }
    if (data_ov004_0220a340 != 0) {
        func_ov004_021df374(ownText, &own);
        func_ov004_021df374(bssidText, &bssid);
    }
    return 1;
}
