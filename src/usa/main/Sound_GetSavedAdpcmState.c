#include "../game/sound.h"

typedef struct {
    short         value;
    unsigned char extra;
    unsigned char sub;
} SavedAdpcmState;

int Sound_GetSavedAdpcmState(SoundStreamPlayer *player, SavedAdpcmState *out, int key, int sub) {
    int i;
    SoundAdpcmSlot *slot = player->data->slots;

    for (i = 0; i < 16; i++, slot++) {
        if (slot->key == key && slot->sub == sub) {
            out->value = slot->value;
            out->extra = slot->extra;
            out->sub = sub;
            return 1;
        }
    }
    return 0;
}
