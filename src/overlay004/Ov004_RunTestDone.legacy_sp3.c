#include "ov004_wifi.h"

void Ov004_RunTestDone(void) {
    Ov004_CountTestDoneFrames();
    Ov004_UpdateTestDone();
}
