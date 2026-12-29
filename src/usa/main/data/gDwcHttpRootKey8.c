#include "../../game/cps.h"

extern char gDwcHttpRootKey8Name[];
extern int gDwcHttpRootKey8Exponent;
extern u8 gDwcHttpRootKey8Modulus[128];

CpsSslPublicKey gDwcHttpRootKey8 = {
    gDwcHttpRootKey8Name, sizeof(gDwcHttpRootKey8Modulus), gDwcHttpRootKey8Modulus, 3, (u8 *)&gDwcHttpRootKey8Exponent,
};
