#include "../game/sequence_player.h"
#include "../game/library_objects.h"

void NNSi_SndFaderUpdate(SndFader *fader) {
    if (fader->frame < fader->frameCount) {
        fader->frame = fader->frame + 1;
    }
}
