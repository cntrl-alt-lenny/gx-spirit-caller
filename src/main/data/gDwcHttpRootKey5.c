#include "game/cps.h"

extern char data_020fef44[];
extern int data_020fef2c;
extern u8 data_020fef94[128];

CpsSslPublicKey gDwcHttpRootKey5 = {
    data_020fef44, sizeof(data_020fef94), data_020fef94, 3, (u8 *)&data_020fef2c,
};
