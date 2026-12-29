#include "../game/sound_capture.h"
#include "../game/library_objects.h"

extern SndStreamChannel gNNS_SndStrmChannels[16];

extern void *gSndStrmBufferPointers[];
extern int _u32_div_f(int a, int b);

void StrmCallback(SndStrm *strm, int status) {
    int blockSize = _u32_div_f(strm->bufferSize, strm->interval);
    int blockOffset = blockSize * strm->curBlock;
    int i;

    for (i = 0; i < strm->channelCount; i++) {
        int buffer = gNNS_SndStrmChannels[strm->channelNo[i]].buffer;

        gSndStrmBufferPointers[i] = (void *)(buffer + blockOffset);
    }
    strm->callback(status, strm->channelCount, gSndStrmBufferPointers, blockSize, strm->format,
                   strm->callbackArg);
    strm->curBlock = strm->curBlock + 1;
    if (strm->curBlock >= strm->interval) {
        strm->curBlock = 0;
    }
}
