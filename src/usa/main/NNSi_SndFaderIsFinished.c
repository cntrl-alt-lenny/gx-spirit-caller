#include "../game/sequence_player.h"
#include "../game/library_objects.h"

int NNSi_SndFaderIsFinished(SndFader *fader) {
    return fader->frame >= fader->frameCount;
}
