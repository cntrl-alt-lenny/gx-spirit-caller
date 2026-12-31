/* Decode IMA ADPCM: `count` samples of `in` from sample `start` on, continuing from `state`. */
#include "../../game/irq_callback.h"
#include "../../game/sound_memory.h"
#include "../../game/sound_stream.h"

typedef unsigned int u32;
#include "../../game/sound.h"

void Sound_DecodeAdpcm(const unsigned char *in, short *out, int count, int start, SoundStreamChannel *state) {
    int sample = state->adpcm.sample;
    int index = state->adpcm.index;
    int word;
    int i = 0;
    const int *next = (const int *)in;

    start &= 7;
    if (start != 0) {
        next = (const int *)((u32)in & ~3);
        word = *next++;
        word >>= start * 4;
        i = start - 8;
        count += i;
    }
    for (; i < count; i++) {
        if ((i & 7) == 0) {
            word = *next++;
        }
        int diff = gSoundAdpcmDiffTable[word & 7][index];
        if (word & 8) {
            sample -= diff;
            if (sample < -0x8000) {
                sample = -0x8000;
            }
        } else {
            sample += diff;
            if (sample > 0x7fff) {
                sample = 0x7fff;
            }
        }
        index += (signed char)gDtcmStart[word & 0xf];
        if (index < 0) {
            index = 0;
        } else if (index >= 89) {
            index = 88;
        }
        *out++ = sample;
        word >>= 4;
    }
    state->adpcm.sample = sample;
    state->adpcm.index = index;
}
