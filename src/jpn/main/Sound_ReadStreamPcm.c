#include <nitro/mi.h>

typedef unsigned int u32;
typedef unsigned short u16;
#include "../game/sound.h"

extern int File_ReadRomLocked(int *pos, int offset, void *buf, int count);

int Sound_ReadStreamPcm(SoundStreamPlayer *self, void **buffers, int index) {
    int i = 0;
    SoundStreamCursor *base = &self->cursors[index];
    int samples = self->blockSamples;
    u32 stride = self->sampleBytes;
    int done;
    unsigned char *row = (unsigned char *)base;
    int total = 0;
    int *romBase = &self->romBase[index];
    do {
        /* row advances one channel. Keep base for the final cursor update. */
        SoundStreamChannel *channel = &((SoundStreamCursor *)row)->channels[0];
        u32 offset = channel->offset;
        done = channel->filled;
        if (done < samples) {
            int last = 0;
            int count = samples - done;
            char *dest;
            u32 source;
            int bytes;
            if (offset + count >= self->end) {
                last = 1;
                count = self->end - offset;
            }
            dest = (char *)buffers[i] + done * stride;
            bytes = count * stride;
            source = self->header->dataOffset + self->pos + offset * stride;
            if (i != 0) {
                source += self->channelOffset;
            }
            if (index == 0) {
                int lines = 0xb6 - *(volatile u16 *)0x04000006;
                if (lines <= -42) {
                    lines += 0x107;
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
                channel->offset = self->header->loopStart;
                if (self->header->loop == 0) {
                    int remain = samples - count;
                    if (remain > 0) {
                        MI_CpuFill8(dest + bytes, 0, remain * stride);
                    }
                    done = samples;
                    channel->filled = (u16)samples;
                    channel->offset = self->header->sampleCount;
                    self->flags |= SOUND_STREAM_NO_LOOP;
                }
            }
        }
        total += done;
        i++;
        row += sizeof(*channel);
    } while (i < self->channelCount);
    if (total != samples * self->channelCount) {
        return 0;
    }
    base->pos = base->pos0;
    base->blockCount++;
    return 1;
}

