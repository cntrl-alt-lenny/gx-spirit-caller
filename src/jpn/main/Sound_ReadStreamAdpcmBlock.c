typedef unsigned int u32;
typedef unsigned short u16;
#include "../game/sound.h"

#define ADPCM_BLOCK_SAMPLES 1016

extern int File_ReadRomLocked(int *pos, int offset, void *buf, int count);

int Sound_ReadStreamAdpcmBlock(SoundStreamPlayer *self, int index) {
    u32 i;
    u32 block;
    u32 offset;
    int last;
    unsigned char *row;
    int *romBase;
    block = self->cursors[index].pos / ADPCM_BLOCK_SAMPLES;
    row = (unsigned char *)&self->cursors[index];
    romBase = &self->romBase[index];
    u32 blockOffset = block * ADPCM_BLOCK_SAMPLES;
    void *buffers[2];
    buffers[0] = self->adpcmBytes + (index << 9);
    buffers[1] = self->adpcmBytes + 0x400 + (index << 9);
    i = 0;
    do {
        /* row advances one channel. The cursor index and ROM base stay fixed. */
        SoundStreamChannel *channel = &((SoundStreamCursor *)row)->channels[0];

        if (block != channel->block) {
            offset = self->header->blockSamples;
            u32 len = self->header->blockBytes;
            last = 0;
            u32 source;
            if (block + 1 >= self->header->blockCount) {
                offset = self->header->lastBlockSamples;
                len = self->header->lastBlockBytes;
                last = 1;
            }
            source = self->header->dataOffset + self->pos + self->channelCount * (block << 9);
            source += i * len;
            if (index == 0) {
                int lines = 0xb6 - *(volatile u16 *)0x04000006;
                if (lines <= -42) {
                    lines += 0x107;
                }
                if (lines < 0) {
                    return 0;
                }
            }
            if (!File_ReadRomLocked(romBase, source, buffers[i], len)) {
                return 0;
            }
            channel->offset = blockOffset + offset;
            channel->block = (u16)block;
            if (last) {
                channel->offset = self->header->loopStart;
                if (self->header->loop == 0) {
                    channel->offset = self->header->sampleCount;
                    self->flags |= SOUND_STREAM_NO_LOOP;
                }
            }
        }
        row += sizeof(*channel);
        i++;
    } while (i < self->channelCount);
    return 1;
}

