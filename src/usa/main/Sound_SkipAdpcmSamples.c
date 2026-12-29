#include "../game/irq_callback.h"
#include "../game/sound_memory.h"
#include "game/adpcm_state.h"

void Sound_SkipAdpcmSamples(AdpcmState *state, const unsigned char *in, int count) {
    int sample;
    int index;
    int word;
    int diff;
    int i;

    index = in[2];
    sample = *(short *)in;
    in += 4;
    if (index < 0 || index >= 89) {
        index = 0;
    }
    for (i = 0; i < count; i++) {
        if ((i & 7) == 0) {
            word = *(int *)in;
            in += 4;
        }
        diff = gSoundAdpcmDiffTable[word & 7][index];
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
        word >>= 4;
    }
    state->sample = sample;
    state->index = index;
}
