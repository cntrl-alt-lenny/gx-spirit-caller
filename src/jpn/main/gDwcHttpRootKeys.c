/* gDwcHttpRootKeys (44 bytes = 11 pointers). */
#include "../game/cps_keys.h"
#include "../game/cps.h"

CpsSslPublicKey *gDwcHttpRootKeys[11] = {
    &gDwcHttpRootKey0,
    &gDwcHttpRootKey_VeriSignClass3G2,
    &gDwcHttpRootKey2,
    &gDwcHttpRootKey3,
    &gDwcHttpRootKey4,
    &gDwcHttpRootKey5,
    &gDwcHttpRootKey6,
    &gDwcHttpRootKey_BaltimoreCyberTrust,
    &gDwcHttpRootKey8,
    &gDwcHttpRootKey9,
    &gDwcHttpRootKey10,
};
