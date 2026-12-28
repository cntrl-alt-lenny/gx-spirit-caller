#include "../../game/cps.h"

extern char data_020fed14[];
extern int data_020fecfc;
extern u8 data_020fed4c[256];

CpsSslPublicKey gDwcHttpRootKey_BaltimoreCyberTrust = {
    data_020fed14, sizeof(data_020fed4c), data_020fed4c, 3, (u8 *)&data_020fecfc,
};
