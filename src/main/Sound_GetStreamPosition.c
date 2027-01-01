/* The position of a stream in milliseconds. 0 without a stream; 1 if the stream is not
 * SOUND_STREAM_PREPARED yet or still at its start. */

#include "game/sound_stream.h"

extern int _u32_div_f(int a, int b);

#include "game/sound.h"

int Sound_GetStreamPosition(SoundStreamPlayer *ctx) {
    int r;
    if (ctx == 0) {
        return 0;
    }
    if ((ctx->flags & SOUND_STREAM_PREPARED) == 0) {
        return 1;
    }
    r = _u32_div_f(ctx->cursors[1].pos * 1000, ctx->header->sampleRate);
    if (r == 0) {
        return 1;
    }
    return r;
}
