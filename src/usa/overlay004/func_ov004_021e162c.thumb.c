#pragma thumb on
#include "ov004_warp.h"
/* Makes the key of the first messages. */
int func_ov004_021e162c(WarpFirstKey *key, WarpSockaddr *unused) {
    WarpMac bssid;
    WarpMac own;
    char ownText[0x20];
    char bssidText[0x20];
    __memcpy(&key->tag, &data_ov004_0220a1a4, sizeof(key->tag));
    __memcpy(&bssid, &data_ov004_022923bc, sizeof(bssid));
    bssid.bytes[0] &= 0xfd;
    func_ov004_021e1748(own.bytes);
    __memcpy(&data_ov004_022923b4, &own, sizeof(own));
    if (func_020a734c(&bssid, &own, sizeof(own)) <= 0) {
        __memcpy(&key->high, &own, sizeof(own));
        __memcpy(&key->low, &bssid, sizeof(bssid));
    } else {
        __memcpy(&key->high, &bssid, sizeof(bssid));
        __memcpy(&key->low, &own, sizeof(own));
    }
    if (data_ov004_0220a0e0 != 0) {
        func_ov004_021df160(ownText, &own);
        func_ov004_021df160(bssidText, &bssid);
    }
    return 1;
}
