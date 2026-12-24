#include "ov004_wifi.h"

extern char *func_020a1da0(u32 x);

PlayerLabel *Ov004_GetMoveChildInfo(void) {
    return (PlayerLabel *)func_020a1da0(1);
}
