#include "../game/download_play.h"

int Mb_HasStarted(void) {
    return gMbCommWork->isStarted == 1;
}
