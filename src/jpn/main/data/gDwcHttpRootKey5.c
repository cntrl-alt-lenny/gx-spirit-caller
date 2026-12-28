#include "../../game/cps.h"

extern char data_020fee64[];
extern int data_020fee4c;
extern u8 data_020feeb4[128];

CpsSslPublicKey gDwcHttpRootKey5 = {
    data_020fee64, sizeof(data_020feeb4), data_020feeb4, 3, (u8 *)&data_020fee4c,
};
