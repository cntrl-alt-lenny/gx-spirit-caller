#include "game/hw_registers.h"
#include "game/file_io.h"
#include "game/sound_stream.h"
#include "game/types.h"
#include <nitro/mi.h>

#include "game/sound.h"

/* Reads what is missing of one block for each channel of cursor `index` from the card. At the
 * end of the data it goes back to the loop start, or without a loop fills up with silence.
 * Returns 1 when the block is complete; 0 also when the frame is too far on for the read
 * (cursor 0 only). */
int Sound_ReadStreamPcm(SoundStreamPlayer *player, void **buffers, int index) {
    int i = 0;
    SoundStreamCursor *cursor = &player->cursors[index];
    int samples = player->blockSamples;
    u32 stride = player->sampleBytes;
    int done;
    unsigned char *row = (unsigned char *)cursor;
    int total = 0;
    int *romBase = &player->romBase[index];

    do {
        /* row advances one channel. Keep cursor for the final update. */
        SoundStreamChannel *channel = &((SoundStreamCursor *)row)->channels[0];
        u32 offset = channel->offset;

        done = channel->filled;
        if (done < samples) {
            int last = 0;
            int count = samples - done;
            char *dest;
            u32 source;
            int bytes;

            if (offset + count >= player->end) {
                last = 1;
                count = player->end - offset;
            }
            dest = (char *)buffers[i] + done * stride;
            bytes = count * stride;
            source = player->header->dataOffset + player->pos + offset * stride;
            if (i != 0) {
                source += player->channelOffset;
            }
            if (index == 0) {
                /* No read from line 183 to 223 of the 263 lines of a frame. */
                int lines = 182 - REG_VCOUNT;

                if (lines <= -42) {
                    lines += 263;
                }
                if (lines < 0) {
                    return 0;
                }
            }
            if (!File_ReadRomLocked(romBase, source, dest, bytes)) {
                return 0;
            }
            done += count;
            channel->offset += count;
            channel->filled = done;
            if (last) {
                channel->offset = player->header->loopStart;
                if (player->header->loop == 0) {
                    int remain = samples - count;

                    if (remain > 0) {
                        MI_CpuFill8(dest + bytes, 0, remain * stride);
                    }
                    done = samples;
                    channel->filled = (u16)samples;
                    channel->offset = player->header->sampleCount;
                    player->flags |= SOUND_STREAM_NO_LOOP;
                }
            }
        }
        total += done;
        i++;
        row += sizeof(*channel);
    } while (i < player->channelCount);
    if (total != samples * player->channelCount) {
        return 0;
    }
    cursor->pos = cursor->pos0;
    cursor->blockCount++;
    return 1;
}
