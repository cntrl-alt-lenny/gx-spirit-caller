#include "../game/download_play.h"

extern int gMbTaskWorker;

int Mb_HasTaskWorker(void) {
    return gMbTaskWorker != 0;
}
