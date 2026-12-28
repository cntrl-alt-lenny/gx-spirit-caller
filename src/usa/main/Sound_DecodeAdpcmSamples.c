#include <nitro/mi.h>

typedef unsigned int u32;
typedef unsigned short u16;
#include "../game/sound.h"

#define ADPCM_BLOCK_SAMPLES 1016
#define BUFFER_SAMPLES 256

typedef struct { short sample; unsigned char index; } adpcm_0203b2f4_t;
typedef struct { short value; unsigned char extra, sub; } out_0203aeec_t;
typedef SoundStreamPlayer obj_0203aeec_t;
extern int Sound_GetSavedAdpcmState(obj_0203aeec_t *o, out_0203aeec_t *out, int key, int sub);
extern void Sound_SkipAdpcmSamples(adpcm_0203b2f4_t *state, const unsigned char *in, int count);
extern void Sound_DecodeAdpcm(const unsigned char *in, short *out, int count, int start, SoundStreamChannel *state);

static inline void save_state(SoundStreamPlayer *self, SoundStreamChannel *state, int next) {
    SoundStreamData *data = self->data;
    int j;
    int sub = state->sub;
    SoundAdpcmSlot *slot = data->slots;
    for (j = 0; j < 16; j++, slot++) {
        if (slot->key == next && slot->sub == sub) {
            return;
        }
    }
    {
        int cursor = self->nextAdpcmSlot & 15;
        SoundAdpcmSlot *slots = data->slots;
        SoundAdpcmSlot *dest = &slots[cursor];
        dest->key = next;
        *(int *)&dest->value = *(int *)state;
        self->nextAdpcmSlot = cursor + 1;
    }
}

static inline void clear_tail(SoundStreamPlayer *self, SoundStreamCursor *stream, void **buffers) {
    int count;
    stream->samplePosition = self->header->sampleCount;
    count = BUFFER_SAMPLES - stream->filled;
    if (count != 0) {
        int i = 0;
        u32 bytes = count * 2;
        int used = BUFFER_SAMPLES - count;
        do {
            MI_CpuFill8((short *)buffers[i] + used, 0, bytes);
            i++;
        } while (i < self->channelCount);
    }
}

int Sound_DecodeAdpcmSamples(SoundStreamPlayer *self, void **buffers, int index) {
    SoundStreamCursor *stream;
    int block;
    u32 len;
    int count;
    int pos;
    int i;
    u32 offset;
    pos = self->data->streams[index].samplePosition;
    block = pos / ADPCM_BLOCK_SAMPLES;
    stream = &self->data->streams[index];
    offset = pos - block * ADPCM_BLOCK_SAMPLES;
    len = self->header->blockSamples;
    if ((u32)(block + 1) >= self->header->blockCount) {
        len = self->header->lastBlockSamples;
    }
    count = (int)self->end - pos;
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
        unsigned char *in = self->adpcm[i][index] + ((u32)offset >> 1);
        SoundStreamChannel *state = &stream->channels[i];
        if (offset == 0) {
            typedef struct { u16 sample, extra; } Header;
            *(Header *)state = *(Header *)in;
        } else {
            if (index != 0 || state->sub == 0xff) {
                if (Sound_GetSavedAdpcmState(self, (out_0203aeec_t *)state, pos, i) == 0) {
                    Sound_SkipAdpcmSamples((adpcm_0203b2f4_t *)state, self->adpcm[i][index], offset);
                }
            }
        }
        state->sub = i;
        Sound_DecodeAdpcm(in + 4, (short *)buffers[i] + stream->filled, count, offset, state);
        save_state(self, state, pos + count);
        i++;
    } while (i < self->channelCount);
    stream->samplePosition += count;
    stream->filled += count;
    if (((u32)(offset + count) >= len && (u32)block + 1 >= self->header->blockCount &&
        (stream->samplePosition = self->header->loopStart, self->header->loop == 0) &&
        (clear_tail(self, stream, buffers), 1)) || stream->filled >= BUFFER_SAMPLES) {
        stream->blockCount++;
        Sound_ResetStreamBlockFill(stream);
        return 1;
    }
    return 0;
}
