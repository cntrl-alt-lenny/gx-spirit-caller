#pragma thumb on
#include "ov004_warp.h"

/* The driver's handler: puts a message into the ring, unless it is full. */
void Ov004_PostWarpMessage(int message, int value) {
    if (gOv004_WarpMessageIn + 1 != gOv004_WarpMessageNext &&
        gOv004_WarpMessageIn != gOv004_WarpMessageNext + 3) {
        gOv004_WarpMessages[gOv004_WarpMessageIn] = message;
        gOv004_WarpMessageIn++;
        if (gOv004_WarpMessageIn >= 4) {
            gOv004_WarpMessageIn = 0;
        }
    }
}
