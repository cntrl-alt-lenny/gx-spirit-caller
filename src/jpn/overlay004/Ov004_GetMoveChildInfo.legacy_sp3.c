#include "ov004_wifi.h"

extern char *func_020a1cac(u32 x);

PlayerLabel *Ov004_GetMoveChildInfo(void) {
    return (PlayerLabel *)func_020a1cac(1);
}
