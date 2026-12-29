#include "../game/sequence_player.h"
#include "../game/library_objects.h"

void NNS_SndPlayerPause(void *handle, int paused) {
    NNSi_SndPlayerPause(((SndHandle *)handle)->player, paused);
}
