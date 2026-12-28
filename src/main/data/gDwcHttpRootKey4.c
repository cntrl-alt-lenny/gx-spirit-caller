#include "game/cps.h"

extern char data_020feca8[];
extern int data_020fec90;
extern u8 data_020fecdc[256];

CpsSslPublicKey gDwcHttpRootKey4 = {
    data_020feca8, sizeof(data_020fecdc), data_020fecdc, 3, (u8 *)&data_020fec90,
};
