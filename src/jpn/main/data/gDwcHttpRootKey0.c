#include "../../game/cps.h"

extern char data_020ff45c[];
extern int data_020ff444;
extern u8 data_020ff4f8[256];

CpsSslPublicKey gDwcHttpRootKey0 = {
    data_020ff45c, sizeof(data_020ff4f8), data_020ff4f8, 3, (u8 *)&data_020ff444,
};
