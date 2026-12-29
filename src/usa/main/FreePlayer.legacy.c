#include "../game/library_objects.h"

void FreePlayer(struct SndArcStrmPlayer *self) {
    if (self->unk14c != 0) {
        *self->unk14c = 0;
        self->unk14c = 0;
    }
    ((volatile SndArcStrmPlayer *)self)->flags.active = 0;
    ((volatile SndArcStrmPlayer *)self)->flags.startRequested = 0;
    ((volatile SndArcStrmPlayer *)self)->flags.playing = 0;
}
