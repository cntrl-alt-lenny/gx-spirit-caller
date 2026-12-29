#include "../../game/cps.h"

extern char gDwcHttpRootKey2Name[];
extern int gDwcHttpRootKey2Exponent;
extern u8 gDwcHttpRootKey2Modulus[128];

CpsSslPublicKey gDwcHttpRootKey2 = {
    gDwcHttpRootKey2Name, sizeof(gDwcHttpRootKey2Modulus), gDwcHttpRootKey2Modulus, 3, (u8 *)&gDwcHttpRootKey2Exponent,
};
