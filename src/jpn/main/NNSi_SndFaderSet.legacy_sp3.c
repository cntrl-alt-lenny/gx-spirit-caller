#include "../game/library_objects.h"

extern int NNSi_SndFaderGet(SndFader *self);

void NNSi_SndFaderSet(SndFader *self, int target, int frames) {
    self->start = NNSi_SndFaderGet(self);
    self->target = target;
    self->frameCount = frames;
    self->frame = 0;
}
