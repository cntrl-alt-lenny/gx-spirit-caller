#include "../game/sound_stream.h"

int Sound_GetSavedAdpcmState(SoundStreamPlayer *player, AdpcmState *out, int key, int channel) {
    int i;
    SoundAdpcmSlot *slot = player->data->slots;

    for (i = 0; i < 16; i++, slot++) {
        if (slot->key == key && slot->adpcm.channel == channel) {
            out->sample = slot->adpcm.sample;
            out->index = slot->adpcm.index;
            out->channel = channel;
            return 1;
        }
    }
    return 0;
}
