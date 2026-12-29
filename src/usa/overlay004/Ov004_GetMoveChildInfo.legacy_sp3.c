#include "../game/download_images.h"
#include "ov004_wifi.h"

PlayerLabel *Ov004_GetMoveChildInfo(void) {
    return (PlayerLabel *)Mb_GetChildUserInfo(1);
}
