#include "../../game/http_key_data.h"
#include "../../game/cps.h"

CpsSslPublicKey gDwcHttpRootKey_BaltimoreCyberTrust = {
    gDwcHttpRootKey_BaltimoreCyberTrustName, sizeof(gDwcHttpRootKey_BaltimoreCyberTrustModulus), gDwcHttpRootKey_BaltimoreCyberTrustModulus, 3, (u8 *)&gDwcHttpRootKey_BaltimoreCyberTrustExponent,
};
