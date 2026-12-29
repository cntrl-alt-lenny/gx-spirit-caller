#include "../game/sequence_player.h"
#include "../game/library_objects.h"

extern SndPlayerGroup gNNSi_SndPlayers[32];

void NNS_SndPlayerSetPlayableSeqCount(int idx, int v) {
    gNNSi_SndPlayers[idx].maxPlayers = (unsigned short)v;
}
