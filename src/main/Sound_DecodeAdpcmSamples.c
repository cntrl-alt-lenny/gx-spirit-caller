#include "game/sound_stream.h"
#include <nitro/mi.h>

typedef unsigned int u32;

#define ADPCM_BLOCK_SAMPLES 1016
#define BUFFER_SAMPLES 256

static inline void save_state(SoundStreamPlayer *player, SoundStreamChannel *state, int next) {
    SoundStreamData *data = player->data;
    int j;
    int channel = state->adpcm.channel;
    SoundAdpcmSlot *slot = data->slots;
    for (j = 0; j < 16; j++, slot++) {
        if (slot->key == next && slot->adpcm.channel == channel) {
            return;
        }
    }
    {
        int cursor = player->nextAdpcmSlot & 15;
        SoundAdpcmSlot *slots = data->slots;
        SoundAdpcmSlot *dest = &slots[cursor];
        dest->key = next;
        /* The cache takes one aligned word. A record copy reads two halfwords. */
        dest->adpcmWord = state->adpcmWord;
        player->nextAdpcmSlot = cursor + 1;
    }
}

static inline void clear_tail(SoundStreamPlayer *player, SoundStreamCursor *stream, void **buffers) {
    int count;
    stream->samplePosition = player->header->sampleCount;
    count = BUFFER_SAMPLES - stream->filled;
    if (count != 0) {
        int i = 0;
        u32 bytes = count * 2;
        int used = BUFFER_SAMPLES - count;
        do {
            MI_CpuFill8((short *)buffers[i] + used, 0, bytes);
            i++;
        } while (i < player->channelCount);
    }
}

int Sound_DecodeAdpcmSamples(SoundStreamPlayer *player, void **buffers, int index) {
    SoundStreamCursor *stream;
    int block;
    u32 len;
    int count;
    int pos;
    int i;
    u32 offset;
    pos = player->data->streams[index].samplePosition;
    block = pos / ADPCM_BLOCK_SAMPLES;
    stream = &player->data->streams[index];
    offset = pos - block * ADPCM_BLOCK_SAMPLES;
    len = player->header->blockSamples;
    if ((u32)(block + 1) >= player->header->blockCount) {
        len = player->header->lastBlockSamples;
    }
    count = (int)player->end - pos;
    if (count > BUFFER_SAMPLES) {
        count = BUFFER_SAMPLES;
    }
    if (stream->filled + count > BUFFER_SAMPLES) {
        count = BUFFER_SAMPLES - stream->filled;
    }
    if ((u32)(offset + count) > ADPCM_BLOCK_SAMPLES) {
        count = ADPCM_BLOCK_SAMPLES - offset;
    }
    i = 0;
    do {
        unsigned char *in = player->adpcm[i][index] + ((u32)offset >> 1);
        SoundStreamChannel *state = &stream->channels[i];
        if (offset == 0) {
            state->adpcm = *(const AdpcmState *)in;
        } else {
            if (index != 0 || state->adpcm.channel == 0xff) {
                if (Sound_GetSavedAdpcmState(player, &state->adpcm, pos, i) == 0) {
                    Sound_SkipAdpcmSamples(&state->adpcm, player->adpcm[i][index], offset);
                }
            }
        }
        state->adpcm.channel = i;
        Sound_DecodeAdpcm(in + 4, (short *)buffers[i] + stream->filled, count, offset, state);
        save_state(player, state, pos + count);
        i++;
    } while (i < player->channelCount);
    stream->samplePosition += count;
    stream->filled += count;
    if (((u32)(offset + count) >= len && (u32)block + 1 >= player->header->blockCount &&
        (stream->samplePosition = player->header->loopStart, player->header->loop == 0) &&
        (clear_tail(player, stream, buffers), 1)) || stream->filled >= BUFFER_SAMPLES) {
        stream->blockCount++;
        Sound_ResetStreamBlockFill(stream);
        return 1;
    }
    return 0;
}
