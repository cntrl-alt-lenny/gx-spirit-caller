#include <nitro/mi.h>
#include "../game/sound.h"

/* If a copy is pending and source is the second cursor, makes it the first one. With unkbf set,
 * each channel whose block number changed first gets its second 0x200 bytes of extraBuffer moved
 * to the front. */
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
    if (player->unkbf) {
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
    dest->unk17 = 0xff;
    dest->unk0b = 0xff;
    player->flags &= ~SOUND_STREAM_COPY_PENDING;
}
