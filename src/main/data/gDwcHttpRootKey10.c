#include "game/cps.h"

extern char data_020ff0f0[];
extern int data_020ff0d8;
extern u8 data_020ff140[128];

CpsSslPublicKey gDwcHttpRootKey10 = {
    data_020ff0f0, sizeof(data_020ff140), data_020ff140, 3, (u8 *)&data_020ff0d8,
};
