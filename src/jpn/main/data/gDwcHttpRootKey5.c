#include "../../game/cps.h"

extern char gDwcHttpRootKey5Name[];
extern int gDwcHttpRootKey5Exponent;
extern u8 gDwcHttpRootKey5Modulus[128];

CpsSslPublicKey gDwcHttpRootKey5 = {
    gDwcHttpRootKey5Name, sizeof(gDwcHttpRootKey5Modulus), gDwcHttpRootKey5Modulus, 3, (u8 *)&gDwcHttpRootKey5Exponent,
};
