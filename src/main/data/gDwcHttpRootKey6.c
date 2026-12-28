#include "game/cps.h"

extern char data_020ff02c[];
extern int data_020ff014;
extern u8 data_020ff058[128];

CpsSslPublicKey gDwcHttpRootKey6 = {
    data_020ff02c, sizeof(data_020ff058), data_020ff058, 3, (u8 *)&data_020ff014,
};
