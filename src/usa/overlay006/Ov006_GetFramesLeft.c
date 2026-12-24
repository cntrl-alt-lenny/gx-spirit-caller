#include "../game/ov006_core.h"

#define TIME_LIMIT (180 * 60)                   /* frames */

int Ov006_GetFramesLeft(ListPage *page) {
    int frames;
    int left;

    if (page->mode != PAGE_SIDE_EXCHANGE || page->timed == 0) {
        return 0;
    }
    frames = gSharedState.frame + page->extraFrames - page->startFrame;
    if (frames < 0) {
        frames += 0x10000;
    }
    left = TIME_LIMIT - frames;
    if (left < -1) {
        left = -1;
    }
    return left;
}
