#include "../../game/http_key_data.h"
#include "../../game/cps.h"

CpsSslPublicKey gDwcHttpRootKey2 = {
    gDwcHttpRootKey2Name, sizeof(gDwcHttpRootKey2Modulus), gDwcHttpRootKey2Modulus, 3, (u8 *)&gDwcHttpRootKey2Exponent,
};
