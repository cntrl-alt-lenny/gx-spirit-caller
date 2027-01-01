#include "game/hw_registers.h"
#include "game/file_io.h"
#include "game/sound_stream.h"
#include "game/types.h"
#include "game/sound.h"

#define ADPCM_BLOCK_SAMPLES 1016

int Sound_ReadStreamAdpcmBlock(SoundStreamPlayer *player, int index) {
    u32 i;
    u32 block;
    u32 offset;
    int last;
    unsigned char *row;
    int *romBase;
    block = player->cursors[index].pos / ADPCM_BLOCK_SAMPLES;
    row = (unsigned char *)&player->cursors[index];
    romBase = &player->romBase[index];
    u32 blockOffset = block * ADPCM_BLOCK_SAMPLES;
    void *buffers[2];
    buffers[0] = player->adpcmBytes + (index << 9);
    buffers[1] = player->adpcmBytes + 0x400 + (index << 9);
    i = 0;
    do {
        /* row advances one channel. The cursor index and ROM base stay fixed. */
        SoundStreamChannel *channel = &((SoundStreamCursor *)row)->channels[0];

        if (block != channel->block) {
            offset = player->header->blockSamples;
            u32 len = player->header->blockBytes;
            last = 0;
            u32 source;
            if (block + 1 >= player->header->blockCount) {
                offset = player->header->lastBlockSamples;
                len = player->header->lastBlockBytes;
                last = 1;
            }
            source = player->header->dataOffset + player->pos + player->channelCount * (block << 9);
            source += i * len;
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
            if (!File_ReadRomLocked(romBase, source, buffers[i], len)) {
                return 0;
            }
            channel->offset = blockOffset + offset;
            channel->block = (u16)block;
            if (last) {
                channel->offset = player->header->loopStart;
                if (player->header->loop == 0) {
                    channel->offset = player->header->sampleCount;
                    player->flags |= SOUND_STREAM_NO_LOOP;
                }
            }
        }
        row += sizeof(*channel);
        i++;
    } while (i < player->channelCount);
    return 1;
}

