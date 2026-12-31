/* The position of a stream in milliseconds (guess): the word at 0x20 of f_78 times 1000, divided by the
 * halfword at 0x1c of f_74. 0 without a stream; 1 if bit 0x4000 of f_b0 is clear or the result is 0. */

#include "../game/sound_stream.h"

extern int _u32_div_f(int a, int b);

#include "../game/sound.h"

int Sound_GetStreamPosition(SoundStreamPlayer *ctx) {
    int r;
    if (ctx == 0) {
        return 0;
    }
    if ((ctx->flags & 0x4000) == 0) {
        return 1;
    }
    r = _u32_div_f(ctx->cursors[1].pos * 1000, ctx->header->sampleRate);
    if (r == 0) {
        return 1;
    }
    return r;
}
