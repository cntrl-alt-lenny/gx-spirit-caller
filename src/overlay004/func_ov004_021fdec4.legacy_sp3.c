#include "ov004_wifi.h"

extern void CARD_UnlockRom(unsigned short lockId);
extern void CARD_LockRom(unsigned short lockId);

int func_ov004_021fdec4(void *obj, int msg) {
    switch (msg) {
    case 9:
        CARD_LockRom(data_ov004_02293c70->lockId);
        return 0;
    case 10:
        CARD_UnlockRom(data_ov004_02293c70->lockId);
        return 0;
    case 1:
        return 4;
    }
    return 8;
}
