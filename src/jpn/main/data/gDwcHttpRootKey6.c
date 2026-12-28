#include "../../game/cps.h"

extern char data_020fef4c[];
extern int data_020fef34;
extern u8 data_020fef78[128];

CpsSslPublicKey gDwcHttpRootKey6 = {
    data_020fef4c, sizeof(data_020fef78), data_020fef78, 3, (u8 *)&data_020fef34,
};
