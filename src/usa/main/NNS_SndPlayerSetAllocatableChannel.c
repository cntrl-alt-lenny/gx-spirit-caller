#include "../game/sound_players.h"
#include "../game/sequence_player.h"
#include "../game/library_objects.h"

void NNS_SndPlayerSetAllocatableChannel(int idx, int arg) {
    gNNSi_SndPlayers[idx].channels = arg;
}
