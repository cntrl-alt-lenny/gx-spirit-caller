#include "../game/library_objects.h"

struct Pair {
    int v;
    int w;
};
extern void *gSndStrmBufferPointers[];
extern struct Pair gNNS_SndStrmChannels[];
extern int _u32_div_f(int a, int b);

void StrmCallback(SndStrm *strm, int status) {
    int t = _u32_div_f(strm->bufferSize, strm->interval);
    int base = t * strm->curBlock;
    int i;

    for (i = 0; i < strm->channelCount; i++) {
        int v = gNNS_SndStrmChannels[strm->channelNo[i]].v;

        gSndStrmBufferPointers[i] = (void *)(v + base);
    }
    strm->callback(status, strm->channelCount, gSndStrmBufferPointers, t, strm->format,
                   strm->callbackArg);
    strm->curBlock = strm->curBlock + 1;
    if (strm->curBlock >= strm->interval) {
        strm->curBlock = 0;
    }
}
