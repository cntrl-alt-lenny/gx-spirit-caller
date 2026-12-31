/* Keep a single read of the flags for both tests. */
#include "../game/sound_stream.h"
#include "../game/sound.h"

int Sound_GetStreamReserveLevel(SoundStreamPlayer *p) {
    unsigned short st = p->flags;
    SoundStreamCursor *q;
    int d;

    if (!(st & 0x8000)) {
        return 8;
    }
    if (p->isReady == 0) {
        return 2;
    }
    if (st & 0x2002) {
        return 8;
    }

    q = p->cursors;
    d = q[0].blockCount - q[1].blockCount;
    if (d <= 0) {
        d = 0;
    }
    return d;
}
