#include "../../game/cps.h"

extern char gDwcHttpRootKey_BaltimoreCyberTrustName[];
extern int gDwcHttpRootKey_BaltimoreCyberTrustExponent;
extern u8 gDwcHttpRootKey_BaltimoreCyberTrustModulus[256];

CpsSslPublicKey gDwcHttpRootKey_BaltimoreCyberTrust = {
    gDwcHttpRootKey_BaltimoreCyberTrustName, sizeof(gDwcHttpRootKey_BaltimoreCyberTrustModulus), gDwcHttpRootKey_BaltimoreCyberTrustModulus, 3, (u8 *)&gDwcHttpRootKey_BaltimoreCyberTrustExponent,
};
