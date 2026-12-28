#include "game/cps.h"

extern char data_020ff7cc[];
extern int data_020ff7b4;
extern u8 data_020ff810[128];

CpsSslPublicKey gDwcHttpRootKey3 = {
    data_020ff7cc, 125, data_020ff810, 3, (u8 *)&data_020ff7b4,
};
