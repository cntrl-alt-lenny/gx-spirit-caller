#include "../game/scene2d.h"

void Keys_SetFastRepeat(int delay, int interval) {
    gSharedState.keys.fastDelay = (u8)delay;
    gSharedState.keys.fastInterval = (u8)interval;
}
