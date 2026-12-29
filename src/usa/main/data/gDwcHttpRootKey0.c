#include "../../game/cps.h"

extern char gDwcHttpRootKey0Name[];
extern int gDwcHttpRootKey0Exponent;
extern u8 gDwcHttpRootKey0Modulus[256];

CpsSslPublicKey gDwcHttpRootKey0 = {
    gDwcHttpRootKey0Name, sizeof(gDwcHttpRootKey0Modulus), gDwcHttpRootKey0Modulus, 3, (u8 *)&gDwcHttpRootKey0Exponent,
};
