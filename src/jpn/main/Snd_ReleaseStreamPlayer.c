#include "../game/library_objects.h"

extern void FreeChannel(SndArcStrmPlayer *o);
extern void RemoveCommandByPlayer(void *list, SndArcStrmPlayer *target);
extern void FreePlayer(SndArcStrmPlayer *self);
extern char gSndStreamCommandList[];
extern char *gSndStreamExtraCommandWork;

void Snd_ReleaseStreamPlayer(SndArcStrmPlayer *o) {
    if (o->flags.active == 0) {
        return;
    }
    FreeChannel(o);
    o->releaseCallback(o);
    RemoveCommandByPlayer(gSndStreamCommandList, o);
    if (gSndStreamExtraCommandWork != 0) {
        RemoveCommandByPlayer(gSndStreamExtraCommandWork + 0x4e0, o);
    }
    FreePlayer(o);
}
