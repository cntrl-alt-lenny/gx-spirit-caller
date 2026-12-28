#pragma thumb on
#include "ov004_warp.h"

/* Makes the key of the first messages. */
int Ov004_MakeWarpFirstKey(WarpFirstKey *key, WarpSockaddr *unused) {
    WarpMac bssid;
    WarpMac own;
    char ownText[0x20];
    char bssidText[0x20];

    __memcpy(&key->tag, &gOv004_WarpTag, sizeof(key->tag));
    __memcpy(&bssid, &gOv004_WarpPeerMac, sizeof(bssid));
    bssid.bytes[0] &= 0xfd;
    Ov004_GetWarpOwnMac(own.bytes);
    __memcpy(&gOv004_WarpOwnMac, &own, sizeof(own));
    if (memcmp(&bssid, &own, sizeof(own)) <= 0) {
        __memcpy(&key->high, &own, sizeof(own));
        __memcpy(&key->low, &bssid, sizeof(bssid));
    } else {
        __memcpy(&key->high, &bssid, sizeof(bssid));
        __memcpy(&key->low, &own, sizeof(own));
    }
    if (gOv004_WarpFormatsAddresses != 0) {
        Ov004_FormatWarpMac(ownText, &own);
        Ov004_FormatWarpMac(bssidText, &bssid);
    }
    return 1;
}
