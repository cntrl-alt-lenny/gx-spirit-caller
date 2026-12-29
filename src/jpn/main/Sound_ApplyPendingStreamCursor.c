#include <nitro/mi.h>
#include "../game/sound.h"

/* For a pending switch, copy 0x200 bytes of compressed ADPCM input per channel whose block
 * changed, then promote the second cursor and reset the block fill for all formats. */
void Sound_ApplyPendingStreamCursor(SoundStreamPlayer *player, SoundStreamCursor *source) {
    unsigned int i;
    char *from;
    char *to;
    unsigned int offset;
    SoundStreamCursor *dest;

    if (!(player->flags & SOUND_STREAM_COPY_PENDING)) {
        return;
    }
    dest = player->cursors;
    if (source != dest + 1) {
        return;
    }
    if (player->decodeAdpcm) {
        i = 0;
        from = (char *)source;
        to = (char *)dest;
        offset = 0;
        do {
            /* block0 of channel 0, then of the next one 12 bytes on */
            if (((SoundStreamCursor *)to)->block0 != ((SoundStreamCursor *)from)->block0) {
                int *p = (int *)((char *)player->extraBuffer + offset);
                MIi_CpuCopyFast(p + 0x80, p, 0x200);
            }
            i++;
            from += 12;
            to += 12;
            offset += 0x400;
        } while (i < player->channelCount);
    }
    *dest = *source;
    Sound_ResetStreamBlockFill(dest);
    dest->channels[1].adpcm.channel = 0xff;
    dest->channels[0].adpcm.channel = 0xff;
    player->flags &= ~SOUND_STREAM_COPY_PENDING;
}
