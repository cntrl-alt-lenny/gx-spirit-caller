#include "../../game/cps.h"

extern char gDwcHttpRootKey6Name[];
extern int gDwcHttpRootKey6Exponent;
extern u8 gDwcHttpRootKey6Modulus[128];

CpsSslPublicKey gDwcHttpRootKey6 = {
    gDwcHttpRootKey6Name, sizeof(gDwcHttpRootKey6Modulus), gDwcHttpRootKey6Modulus, 3, (u8 *)&gDwcHttpRootKey6Exponent,
};
