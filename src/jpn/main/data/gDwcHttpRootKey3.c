#include "../../game/cps.h"

extern char data_020ff6ec[];
extern int data_020ff6d4;
extern u8 data_020ff730[128];

CpsSslPublicKey gDwcHttpRootKey3 = {
    data_020ff6ec, 125, data_020ff730, 3, (u8 *)&data_020ff6d4,
};
