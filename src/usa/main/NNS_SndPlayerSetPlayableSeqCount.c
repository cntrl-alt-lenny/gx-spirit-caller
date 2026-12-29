#include "../game/sound_players.h"
#include "../game/sequence_player.h"
#include "../game/library_objects.h"

void NNS_SndPlayerSetPlayableSeqCount(int idx, int v) {
    gNNSi_SndPlayers[idx].maxPlayers = (unsigned short)v;
}
