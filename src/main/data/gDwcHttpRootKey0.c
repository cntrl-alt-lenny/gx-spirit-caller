#include "game/cps.h"

extern char data_020ff53c[];
extern int data_020ff524;
extern u8 data_020ff5d8[256];

CpsSslPublicKey gDwcHttpRootKey0 = {
    data_020ff53c, sizeof(data_020ff5d8), data_020ff5d8, 3, (u8 *)&data_020ff524,
};
