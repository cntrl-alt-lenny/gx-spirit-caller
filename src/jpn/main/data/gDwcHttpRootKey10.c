#include "../../game/cps.h"

extern char gDwcHttpRootKey10Name[];
extern int gDwcHttpRootKey10Exponent;
extern u8 gDwcHttpRootKey10Modulus[128];

CpsSslPublicKey gDwcHttpRootKey10 = {
    gDwcHttpRootKey10Name, sizeof(gDwcHttpRootKey10Modulus), gDwcHttpRootKey10Modulus, 3, (u8 *)&gDwcHttpRootKey10Exponent,
};
