#include "../game/sequence_player.h"

struct SndSeqPlayer;

void NNSi_SndPlayerFreeSeqPlayer(void *p) {
    ShutdownPlayer(p);
}
