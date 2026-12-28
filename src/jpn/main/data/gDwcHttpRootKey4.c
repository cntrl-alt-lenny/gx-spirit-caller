#include "../../game/cps.h"

extern char data_020febc8[];
extern int data_020febb0;
extern u8 data_020febfc[256];

CpsSslPublicKey gDwcHttpRootKey4 = {
    data_020febc8, sizeof(data_020febfc), data_020febfc, 3, (u8 *)&data_020febb0,
};
