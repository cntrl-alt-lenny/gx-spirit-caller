#include "../game/library_objects.h"

int NNSi_SndFaderGet(SndFader *self) {
    int total = self->frameCount;
    int cur = self->frame;
    int start;

    if (cur >= total) {
        return self->target;
    }
    start = self->start;
    return start + cur * (self->target - start) / total;
}
