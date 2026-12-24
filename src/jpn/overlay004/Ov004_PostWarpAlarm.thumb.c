#pragma thumb on
#include "ov004_warp.h"

/* The alarm: a message of its own. */
void Ov004_PostWarpAlarm(void *message) {
    Ov004_PostWarpMessage((int)message, 0);
}
