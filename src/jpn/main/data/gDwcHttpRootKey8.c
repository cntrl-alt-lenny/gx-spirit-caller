#include "../../game/cps.h"

extern char data_020ff218[];
extern int data_020ff200;
extern u8 data_020ff298[128];

CpsSslPublicKey gDwcHttpRootKey8 = {
    data_020ff218, sizeof(data_020ff298), data_020ff298, 3, (u8 *)&data_020ff200,
};
