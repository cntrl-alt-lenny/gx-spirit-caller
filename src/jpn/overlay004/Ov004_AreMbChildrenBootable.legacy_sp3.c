#include "ov004_wifi.h"

extern int Mb_IsChildBootable(u32 child);

int Ov004_AreMbChildrenBootable(void) {
    u16 i;

    if (gOv004_MbWork->status.connected == 0) {
        return 0;
    }
    for (i = 1; i < 16; i++) {
        if (gOv004_MbWork->status.connected & (1 << i)) {
            if (Mb_IsChildBootable(i) == 0) {
                return 0;
            }
        }
    }
    return 1;
}
