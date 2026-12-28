#include "game/cps.h"

extern char data_020ff6f0[];
extern int data_020ff6d8;
extern u8 data_020ff734[128];

CpsSslPublicKey gDwcHttpRootKey2 = {
    data_020ff6f0, sizeof(data_020ff734), data_020ff734, 3, (u8 *)&data_020ff6d8,
};
