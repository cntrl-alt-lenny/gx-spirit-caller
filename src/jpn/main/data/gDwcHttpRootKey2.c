#include "../../game/cps.h"

extern char data_020ff610[];
extern int data_020ff5f8;
extern u8 data_020ff654[128];

CpsSslPublicKey gDwcHttpRootKey2 = {
    data_020ff610, sizeof(data_020ff654), data_020ff654, 3, (u8 *)&data_020ff5f8,
};
