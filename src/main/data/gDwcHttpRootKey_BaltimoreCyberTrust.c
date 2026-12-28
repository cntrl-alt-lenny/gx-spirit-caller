#include "game/cps.h"

extern char data_020fedf4[];
extern int data_020feddc;
extern u8 data_020fee2c[256];

CpsSslPublicKey gDwcHttpRootKey_BaltimoreCyberTrust = {
    data_020fedf4, sizeof(data_020fee2c), data_020fee2c, 3, (u8 *)&data_020feddc,
};
