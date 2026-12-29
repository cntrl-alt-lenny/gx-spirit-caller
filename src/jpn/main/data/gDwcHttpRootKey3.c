#include "../../game/cps.h"

extern char gDwcHttpRootKey3Name[];
extern int gDwcHttpRootKey3Exponent;
extern u8 gDwcHttpRootKey3Modulus[128];

CpsSslPublicKey gDwcHttpRootKey3 = {
    gDwcHttpRootKey3Name, 125, gDwcHttpRootKey3Modulus, 3, (u8 *)&gDwcHttpRootKey3Exponent,
};
