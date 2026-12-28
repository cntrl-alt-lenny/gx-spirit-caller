#include "../game/sound.h"

extern SoundStreamPlayer gSoundStreamPlayers[];
extern int Sound_GetStreamReserveLevel(SoundStreamPlayer *p);

SoundStreamPlayer *Sound_FindUrgentStream(void) {
    int i;
    int min = 0x10000000;
    SoundStreamPlayer *o = gSoundStreamPlayers;
    SoundStreamPlayer *best = 0;
    int v;
    int r;

    for (i = 0; i < 8; i++, o++) {
        if (o->flags & 0x8000) {
            r = Sound_GetStreamReserveLevel(o);
            if (o->flags & 0x2000) {
                v = r * 0x5b48;
            } else {
                v = r * o->blockSamples;
                v = v * o->header->timer;
            }
            if (v < min) {
                min = v;
                best = o;
            }
        }
    }
    return best;
}
