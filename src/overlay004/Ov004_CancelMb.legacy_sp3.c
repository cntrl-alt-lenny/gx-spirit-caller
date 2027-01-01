#include "ov004_wifi.h"

void Ov004_CancelMb(void) {
    Ov004_SetMbState(DOWNLOAD_CANCELLED);
    Mb_EndParent();
}
