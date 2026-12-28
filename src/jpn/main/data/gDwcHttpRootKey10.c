#include "../../game/cps.h"

extern char data_020ff010[];
extern int data_020feff8;
extern u8 data_020ff060[128];

CpsSslPublicKey gDwcHttpRootKey10 = {
    data_020ff010, sizeof(data_020ff060), data_020ff060, 3, (u8 *)&data_020feff8,
};
