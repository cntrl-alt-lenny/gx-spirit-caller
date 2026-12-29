#include "../game/sound_capture.h"
#include <nitro/types.h>

#include "../game/library_objects.h"

extern SndArcStrmPlayer gSndArcStrmPlayers[];

void Snd_StopActiveStreams(int arg) {
    int i;
    for (i = 0; i < 4; i++) {
        if (gSndArcStrmPlayers[i].flags.active) {
            StopStrm(&gSndArcStrmPlayers[i], arg);
        }
    }
}
