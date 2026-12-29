#include "../game/sound_capture.h"
#include "../game/sound_buffers.h"
#include "../game/library_objects.h"

extern void RemoveCommandByPlayer(void *list, SndArcStrmPlayer *target);
extern void FreePlayer(SndArcStrmPlayer *self);
extern FndList gSndStreamCommandList;

void Snd_ReleaseStreamPlayer(SndArcStrmPlayer *o) {
    if (o->flags.active == 0) {
        return;
    }
    FreeChannel(o);
    o->releaseCallback(o);
    RemoveCommandByPlayer(&gSndStreamCommandList, o);
    if (gSndStreamExtraCommandWork != 0) {
        RemoveCommandByPlayer(gSndStreamExtraCommandWork + 0x4e0, o);
    }
    FreePlayer(o);
}
