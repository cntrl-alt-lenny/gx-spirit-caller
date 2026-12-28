#include "../game/library_objects.h"

extern void FreeChannel(SndArcStrmPlayer *o);
extern void RemoveCommandByPlayer(void *list, SndArcStrmPlayer *target);
extern void FreePlayer(SndArcStrmPlayer *self);
extern char gSndStreamCommandList[];
extern char *data_021a5760;

void Snd_ReleaseStreamPlayer(SndArcStrmPlayer *o) {
    if (o->flags.active == 0) {
        return;
    }
    FreeChannel(o);
    o->releaseCallback(o);
    RemoveCommandByPlayer(gSndStreamCommandList, o);
    if (data_021a5760 != 0) {
        RemoveCommandByPlayer(data_021a5760 + 0x4e0, o);
    }
    FreePlayer(o);
}
