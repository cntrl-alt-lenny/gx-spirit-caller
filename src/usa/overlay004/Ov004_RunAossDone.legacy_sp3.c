#include "ov004_wifi.h"

void Ov004_RunAossDone(void) {
    Ov004_CountAossDoneFrames();
    Ov004_UpdateAossDone();
}
