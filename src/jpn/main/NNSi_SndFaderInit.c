#include "../game/sequence_player.h"
#include "../game/library_objects.h"

void NNSi_SndFaderInit(SndFader *fader) {
    volatile SndFader *f = fader;       /* each value is read back after it is written */

    f->target = 0;
    f->start = f->target;
    f->frameCount = 0;
    f->frame = f->frameCount;
}
