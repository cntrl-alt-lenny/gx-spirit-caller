#include "../../game/cps.h"

extern char gDwcHttpRootKey4Name[];
extern int gDwcHttpRootKey4Exponent;
extern u8 gDwcHttpRootKey4Modulus[256];

CpsSslPublicKey gDwcHttpRootKey4 = {
    gDwcHttpRootKey4Name, sizeof(gDwcHttpRootKey4Modulus), gDwcHttpRootKey4Modulus, 3, (u8 *)&gDwcHttpRootKey4Exponent,
};
