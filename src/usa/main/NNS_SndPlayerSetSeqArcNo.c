#include "../game/sequence_player.h"
#include "../game/library_objects.h"

void NNS_SndPlayerSetSeqArcNo(SndHandle *p, int b, int c) {
    if (p->player == 0) {
        return;
    }
    p->player->seqType = 2;
    p->player->seqNo = (unsigned short)b;
    p->player->seqIndex = (unsigned short)c;
}
