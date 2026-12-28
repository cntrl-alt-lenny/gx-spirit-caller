#include "game/cps.h"

extern char data_020ff2f8[];
extern int data_020ff2e0;
extern u8 data_020ff378[128];

CpsSslPublicKey gDwcHttpRootKey8 = {
    data_020ff2f8, sizeof(data_020ff378), data_020ff378, 3, (u8 *)&data_020ff2e0,
};
