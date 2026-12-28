#include "../game/sound_state.h"

extern int Sound_SetTempo(int id, int value);

void Sound_SpeedUpAsValueFalls(SoundEntry *o) {
    int limit;
    int value;
    int id;

    if (o->isWatched != 1) {
        return;
    }
    limit = o->watchedLimit;
    value = *o->watchedValue;
    id = -1;
    switch (o->watchedStage) {
    case 0:
        limit >>= 1;
        id = 0x20;
        break;
    case 1:
        limit >>= 2;
        id = 0x30;
        break;
    case 2:
        limit >>= 3;
        id = 0x40;
        break;
    }
    if (id < 0) {
        return;
    }
    if (value > limit) {
        return;
    }
    Sound_SetTempo((int)o, id + 0x100);
    o->watchedStage++;
}
