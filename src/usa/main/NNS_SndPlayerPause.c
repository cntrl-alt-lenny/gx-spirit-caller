#include "../game/library_objects.h"

extern void NNSi_SndPlayerPause(SndSeqPlayer *player, int paused);

void NNS_SndPlayerPause(void *handle, int paused) {
    NNSi_SndPlayerPause(((SndHandle *)handle)->player, paused);
}
