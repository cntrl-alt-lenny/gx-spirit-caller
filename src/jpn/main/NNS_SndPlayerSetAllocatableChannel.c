#include "../game/sequence_player.h"
#include "../game/library_objects.h"

extern SndPlayerGroup gNNSi_SndPlayers[32];

void NNS_SndPlayerSetAllocatableChannel(int idx, int arg) {
    gNNSi_SndPlayers[idx].channels = arg;
}
