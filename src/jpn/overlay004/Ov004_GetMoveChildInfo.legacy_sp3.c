#include "ov004_wifi.h"

extern char *Mb_GetChildUserInfo(u32 x);

PlayerLabel *Ov004_GetMoveChildInfo(void) {
    return (PlayerLabel *)Mb_GetChildUserInfo(1);
}
