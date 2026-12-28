/* The blocks a stream has in reserve: q[0].blockCount - q[1].blockCount, but not below 0. First, in this
 * order: 8 if bit 15 of its flags is clear, 2 if it is not ready, 8 if bit 1 or 13 is set. */
#include "../game/sound.h"

int Sound_GetStreamReserveLevel(SoundStreamPlayer *p) {
    unsigned short st = p->flags;
    SoundStreamCursor *q;
    int d;

    if (!(st & 0x8000)) return 8;
    if (p->isReady == 0) return 2;
    if (st & 0x2002) return 8;

    q = p->cursors;
    d = q[0].blockCount - q[1].blockCount;
    if (d <= 0) d = 0;
    return d;
}
