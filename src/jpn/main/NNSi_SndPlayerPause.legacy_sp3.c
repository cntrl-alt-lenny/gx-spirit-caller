#include "../game/library_objects.h"
extern void SND_PauseSeq(int player, int paused);

void NNSi_SndPlayerPause(SndSeqPlayer *o, int v) {
    if (o == 0) {
        return;
    }
    if (v == o->unk2e) {
        return;
    }
    SND_PauseSeq(o->playerNo, v);
    o->unk2e = v;
}
